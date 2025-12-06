#!/usr/bin/env python3
import os
import time
import subprocess
import shutil
import sys

# ================= CONFIGURACIÓN =================
USER = "a0524298"
PARTITION = "stan"
PROJECT_DIR = os.getcwd() 
RESULTS_DIR = os.path.join(PROJECT_DIR, "test_results")

# --- CONFIGURACIÓN COMPLETA DEL PROYECTO ---
THREADS_LIST = [ 32, 64, 128, 256] # Nos saltamos los mas pequeños para no molestar a los compañeros: 1, 2, 4, 8, 16,
GRAIN_SIZES = [0, 1, 4, 16] # Tamaño de grano de 0 a 256. Saltamos : 64, 256

FILES_TO_MODIFY = {
    "aos_main": "aos/src/main.cpp",
    "soa_main": "soa/src/main.cpp",
    "aos_loop": "aos/src/create_ppm.cpp",
    "soa_loop": "soa/src/render_scene.cpp"
}

# ================= UTILIDADES =================

def log(msg):
    print(msg, flush=True)

def backup_file(filepath):
    """Crea backup solo si no existe."""
    backup_path = filepath + ".bak"
    if not os.path.exists(backup_path):
        shutil.copyfile(filepath, backup_path)

def restore_files():
    """Restaura los archivos originales."""
    for filepath in FILES_TO_MODIFY.values():
        backup_path = filepath + ".bak"
        if os.path.exists(backup_path):
            shutil.copyfile(backup_path, filepath)

def run_command(cmd):
    try:
        subprocess.check_call(cmd, shell=True)
    except subprocess.CalledProcessError:
        log(f"[ERROR] Falló comando: {cmd}")
        # No lanzamos excepción para intentar seguir con el siguiente test si uno falla
        pass

def wait_for_jobs_to_finish():
    log("[WAIT] Esperando trabajos en cola...")
    while True:
        # Filtramos por nombre de job para no bloquear si hay otras cosas
        cmd = f"squeue -u {USER} -h -n build,s5-soa,s5-aos"
        result = subprocess.run(cmd, shell=True, capture_output=True, text=True)
        if not result.stdout.strip():
            break
        time.sleep(5)
    # Pequeña pausa de cortesía para el sistema de archivos
    time.sleep(2)

# ================= MODIFICACIÓN DE CÓDIGO =================

def inject_thread_control(filepath, n_threads):
    with open(filepath, 'r') as f: lines = f.readlines()
    new_lines = []
    header_inserted = False
    
    for line in lines:
        # Insertar Header
        if "#include" in line and not header_inserted:
            if "<tbb/global_control.h>" not in line:
                new_lines.append("#include <tbb/global_control.h>\n")
                header_inserted = True
        
        # Insertar Control
        if "int main" in line and "{" in line:
            new_lines.append(line)
            new_lines.append(f"  tbb::global_control global_limit(tbb::global_control::max_allowed_parallelism, {n_threads});\n")
            continue
        
        # Evitar duplicados si el archivo estaba sucio
        if "tbb::global_control global_limit" in line:
            continue
            
        new_lines.append(line)

    with open(filepath, 'w') as f: f.writelines(new_lines)

def modify_grain_size(filepath, grain_size):
    with open(filepath, 'r') as f: lines = f.readlines()
    new_lines = []
    
    # Determinar variable de límite según archivo
    if "create_ppm.cpp" in filepath:
        var_limit = "image.height"
    else:
        var_limit = "pov.getHeight()"

    # Construir el nuevo constructor
    if grain_size == 0:
        new_chunk = f"tbb::blocked_range<int>(0, {var_limit})"
    else:
        new_chunk = f"tbb::blocked_range<int>(0, {var_limit}, {grain_size})"

    for line in lines:
        if "tbb::blocked_range<int>(" in line:
            start_marker = "tbb::blocked_range<int>("
            end_marker = "),"
            
            start_idx = line.find(start_marker)
            end_idx = line.find(end_marker, start_idx)
            
            if start_idx != -1 and end_idx != -1:
                # Reemplazamos el contenido del constructor manteniendo el resto de la línea
                prefix = line[:start_idx]
                suffix = line[end_idx:] # incluye "),"
                # suffix[1:] elimina el paréntesis de cierre del suffix, 
                # porque new_chunk NO tiene paréntesis de cierre del constructor si usamos la lógica anterior?
                # Espera, mi lógica anterior funcionó: 
                # new_chunk: "range(0, X)" (sin coma)
                # suffix: "), [&]..."
                # Resultado deseado: "range(0, X), [&]..."
                # Por tanto: prefix + new_chunk + suffix[1:] es correcto.
                
                final_line = prefix + new_chunk + suffix[1:]
                new_lines.append(final_line)
                continue
        
        new_lines.append(line)

    with open(filepath, 'w') as f: f.writelines(new_lines)

# ================= MAIN =================

def main():
    if not os.path.exists(RESULTS_DIR): os.makedirs(RESULTS_DIR)
    
    log("=== INICIANDO ORQUESTADOR (FULL RUN) ===")
    
    # 1. Backups Iniciales
    for f in FILES_TO_MODIFY.values(): backup_file(f)
    
    # 2. Permisos Scripts
    subprocess.call("sed -i 's/\r$//' ./render-scripts/*.sh", shell=True)
    subprocess.call("chmod +x ./render-scripts/*.sh", shell=True)
    
    total = len(THREADS_LIST) * len(GRAIN_SIZES)
    cnt = 0

    try:
        for t in THREADS_LIST:
            for g in GRAIN_SIZES:
                cnt += 1
                cfg_id = f"T{t:03d}_G{g:03d}"
                label = "AUTO" if g == 0 else str(g)
                log(f"\n--- [{cnt}/{total}] Hilos: {t} | Grano: {label} ---")
                
                # A. Restaurar Limpio y Modificar
                restore_files()
                inject_thread_control(FILES_TO_MODIFY["aos_main"], t)
                inject_thread_control(FILES_TO_MODIFY["soa_main"], t)
                modify_grain_size(FILES_TO_MODIFY["aos_loop"], g)
                modify_grain_size(FILES_TO_MODIFY["soa_loop"], g)
                
                # B. Compilar
                log("[BUILD] Compilando...")
                subprocess.call("rm -rf out/ build/", shell=True)
                run_command(f"sbatch -p {PARTITION} ./render-scripts/build.sh")
                wait_for_jobs_to_finish()
                
                # C. Ejecutar (Modo Valiente: confiamos en que el build funcionó)
                # Sabemos que el ejecutable termina en: out/build/default/soa/Release/render-soa
                log(f"[RUN] Ejecutando tests -> {cfg_id}")
                
                run_command(f"sbatch -p {PARTITION} --output=\"{RESULTS_DIR}/{cfg_id}_aos.log\" ./render-scripts/run_s5_aos.sh")
                run_command(f"sbatch -p {PARTITION} --output=\"{RESULTS_DIR}/{cfg_id}_soa.log\" ./render-scripts/run_s5_soa.sh")
                wait_for_jobs_to_finish()

    except KeyboardInterrupt:
        log("\n[ABORT] Detenido por usuario.")
    finally:
        restore_files()
        log("[FIN] Automatización completada.")

if __name__ == "__main__":
    main()