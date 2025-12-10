#!/usr/bin/env python3
import os
import time
import subprocess
import shutil
import sys

# ================= CONFIGURACIN =================
USER = "a0472753"
PARTITION = "stan"
PROJECT_DIR = os.getcwd() 
RESULTS_DIR = os.path.join(PROJECT_DIR, "test_results")

# --- CONFIGURACION COMPLETA DEL PROYECTO ---
THREADS_LIST = [ 32, 64, 128, 256] 
GRAIN_SIZES = [0, 1, 4, 16] 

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
        log(f"[ERROR] FallO comando: {cmd}")
        pass

def wait_for_jobs_to_finish():
    # 1. FORZAMOS UNA PAUSA INICIAL
    # Esto da tiempo a SLURM a recibir el trabajo y ponerlo en la lista.
    # Sin esto, squeue devuelve vacío inmediatamente y el script cree que ha acabado.
    log("[WAIT] Dando 10 segundos a SLURM para registrar el trabajo...")
    time.sleep(10) 

    log("[WAIT] Monitorizando cola...")
    while True:
        # Consultamos si queda algo en la cola
        cmd = f"squeue -u {USER} -h"
        result = subprocess.run(cmd, shell=True, capture_output=True, text=True)
        
        # Si no sale nada (cadena vacía), es que ha terminado todo
        if not result.stdout.strip():
            break
        
        # Si sigue habiendo trabajos, esperamos 10 segundos más antes de volver a preguntar
        time.sleep(10)
    
    # Pequeña pausa final de seguridad para el sistema de archivos
    time.sleep(2)

# ================= MODIFICACION DE CODIGO =================

def inject_thread_control(filepath, n_threads):
    with open(filepath, 'r') as f: lines = f.readlines()
    new_lines = []
    header_inserted = False
    
    for line in lines:
        # Insertar Header
        if "#include" in line and not header_inserted:
            if "<tbb/global_control.h>" not in line:
                # Añadimos // NOLINT al include por si acaso también se queja ahí
                new_lines.append("#include <tbb/global_control.h> // NOLINT\n")
                header_inserted = True
        
        # Insertar Control
        if "int main" in line and "{" in line:
            new_lines.append(line)
            # CAMBIO IMPORTANTE AQUI:
            # 1. Añadido 'const' al principio.
            # 2. Añadido '// NOLINT' al final para callar a clang-tidy.
            new_lines.append(f"  const tbb::global_control global_limit(tbb::global_control::max_allowed_parallelism, {n_threads}); // NOLINT\n")
            continue
        
        # Evitar duplicados si el archivo estaba sucio
        if "tbb::global_control global_limit" in line:
            continue
            
        new_lines.append(line)

    with open(filepath, 'w') as f: f.writelines(new_lines)

def modify_grain_size(filepath, grain_size):
    with open(filepath, 'r') as f: lines = f.readlines()
    new_lines = []
    
    if "create_ppm.cpp" in filepath:
        var_limit = "image.height"
    else:
        var_limit = "pov.getHeight()"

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
                prefix = line[:start_idx]
                suffix = line[end_idx:] 
                final_line = prefix + new_chunk + suffix[1:]
                new_lines.append(final_line)
                continue
        
        new_lines.append(line)

    with open(filepath, 'w') as f: f.writelines(new_lines)

# ================= MAIN =================

def main():
    if not os.path.exists(RESULTS_DIR): os.makedirs(RESULTS_DIR)
    
    log("=== INICIANDO ORQUESTADOR (FULL RUN ENERGY S1-S5) ===")
    
    for f in FILES_TO_MODIFY.values(): backup_file(f)
    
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
                
                # C. Ejecutar (S1 a S5 Energy)
                log(f"[RUN] Ejecutando tests Energy S1-S5 -> {cfg_id}")
                
                # MODIFICADO: Bucle para ejecutar S1 hasta S5
                for i in range(1, 6): # 1, 2, 3, 4, 5
                    log(f"   > Lanzando Scene {i}...")
                    
                    # Nombres de script y logs dinOmicos
                    script_aos = f"./render-scripts/run_s{i}_aos_energy.sh"
                    script_soa = f"./render-scripts/run_s{i}_soa_energy.sh"
                    
                    log_aos = f"{RESULTS_DIR}/{cfg_id}_s{i}_aos.log"
                    log_soa = f"{RESULTS_DIR}/{cfg_id}_s{i}_soa.log"
                    
                    run_command(f"sbatch -p {PARTITION} --output=\"{log_aos}\" {script_aos}")
                    run_command(f"sbatch -p {PARTITION} --output=\"{log_soa}\" {script_soa}")

                wait_for_jobs_to_finish()

    except KeyboardInterrupt:
        log("\n[ABORT] Detenido por usuario.")
    finally:
        restore_files()
        log("[FIN] AutomatizaciOn completada.")

if __name__ == "__main__":
    main()