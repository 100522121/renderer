#!/usr/bin/env python3
import os
import time
import subprocess
import shutil
import sys

# ================= CONFIGURACION =================
USER = "a0472753"
PARTITION = "stan"
PROJECT_DIR = os.getcwd() 
RESULTS_DIR = os.path.join(PROJECT_DIR, "full_test_results")

# --- PARAMETROS DEL EXPERIMENTO ---
THREADS_LIST = [110, 111, 128, 256] 
GRAIN_SIZES = [0, 1, 4, 16, 64] 
PARTITIONERS = ["tbb::auto_partitioner()", "tbb::simple_partitioner()", "tbb::static_partitioner()"]

# Archivos a modificar
FILES_TO_MODIFY = {
    "aos_main": "aos/src/main.cpp",
    "soa_main": "soa/src/main.cpp",
    "aos_loop": "aos/src/create_ppm.cpp",
    "soa_loop": "soa/src/render_scene.cpp"
}

# Escenarios a probar
SCENARIOS = [3, 4, 5]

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
        log(f"[ERROR] Fallo comando: {cmd}")
        pass

def wait_for_jobs_to_finish():
    log("[WAIT] Dando 5 segundos a SLURM para registrar trabajos...")
    time.sleep(5) 

    log("[WAIT] Monitorizando cola...")
    while True:
        cmd = f"squeue -u {USER} -h"
        result = subprocess.run(cmd, shell=True, capture_output=True, text=True)
        if not result.stdout.strip():
            break
        time.sleep(5)
    
    time.sleep(1)

# ================= MODIFICACION DE CODIGO =================

def inject_thread_control(filepath, n_threads):
    """Inyecta tbb::global_control en el main."""
    with open(filepath, 'r') as f: lines = f.readlines()
    new_lines = []
    header_inserted = False
    
    for line in lines:
        if "#include" in line and not header_inserted:
            if "<tbb/global_control.h>" not in line:
                new_lines.append("#include <tbb/global_control.h> // NOLINT\n")
                header_inserted = True
        
        if "int main" in line and "{" in line:
            new_lines.append(line)
            new_lines.append(f"  const tbb::global_control global_limit(tbb::global_control::max_allowed_parallelism, {n_threads}); // NOLINT\n")
            continue
        
        if "tbb::global_control global_limit" in line:
            continue
            
        new_lines.append(line)

    with open(filepath, 'w') as f: f.writelines(new_lines)

def modify_loop_config(filepath, grain_size, partitioner):
    """
    Modifica la llamada a tbb::parallel_for para cambiar:
    1. El rango (granularidad).
    2. El particionador (tercer argumento).
    Usa estrategia de reemplazo directo sobre cadenas conocidas.
    """
    with open(filepath, 'r') as f: lines = f.readlines()
    final_lines = []
    
    # Determinar la variable limite segun el archivo
    if "create_ppm.cpp" in filepath:
        row_limit = "image.height"
        col_limit = "image.width"
    else: # render_scene.cpp
        row_limit = "pov.getHeight()"
        col_limit = "pov.width"

    # Construir el blocked_range2d
    if grain_size == 0:
        range_str = f"tbb::blocked_range2d<int>(0, {row_limit}, 0, {col_limit})"
    else:
        range_str = f"tbb::blocked_range2d<int>(0, {row_limit}, {grain_size}, 0, {col_limit}, {grain_size})"

    for line in lines:
        # Reemplazo de rango: Buscamos la linea que contenga blocked_range2d<int>(
        if "tbb::blocked_range2d<int>(" in line:
             # Mantenemos la indentacion (espacios antes de tbb::)
             indent = line[:line.find("tbb::")]
             # Si tiene coma al final (común), la ponemos
             comma = "," if line.strip().endswith(",") else ""
             final_lines.append(f"{indent}{range_str}{comma}\n")
             continue
        
        # Reemplazo de particionador
        # Buscamos cualquiera de los particionadores conocidos para reemplazarlo por el nuevo
        replaced = False
        for p_known in ["tbb::auto_partitioner()", "tbb::simple_partitioner()", "tbb::static_partitioner()", "tbb::affinity_partitioner()"]:
            if p_known in line:
                final_lines.append(line.replace(p_known, partitioner))
                replaced = True
                break
        
        if not replaced:
            final_lines.append(line)
        
    with open(filepath, 'w') as f: f.writelines(final_lines)


# ================= MAIN =================

def main():
    if not os.path.exists(RESULTS_DIR): os.makedirs(RESULTS_DIR)
    
    log("=== INICIANDO ORQUESTADOR PARALELO (TIEMPO + ENERGIA) ===")
    
    # 1. Backups iniciales
    for f in FILES_TO_MODIFY.values(): backup_file(f)
    
    # Asegurar scripts ejecutables
    subprocess.call("sed -i 's/\r$//' ./render-scripts/*.sh", shell=True)
    subprocess.call("chmod +x ./render-scripts/*.sh", shell=True)
    
    total_iterations = len(THREADS_LIST) * len(GRAIN_SIZES) * len(PARTITIONERS)
    current_iter = 0

    try:
        for t in THREADS_LIST:
            for g in GRAIN_SIZES:
                for p in PARTITIONERS:
                    current_iter += 1
                    
                    p_name = p.split("::")[1].replace("()", "").replace("_partitioner", "")
                    g_name = str(g)
                    
                    config_id = f"T{t:03d}_G{g_name}_{p_name.upper()}"
                    log(f"\n>>> [{current_iter}/{total_iterations}] Config: {config_id} (Hilos: {t}, Grano: {g_name}, Part: {p_name})")
                    
                    # 1. PREPARAR CODIGO
                    restore_files() 
                    inject_thread_control(FILES_TO_MODIFY["aos_main"], t)
                    inject_thread_control(FILES_TO_MODIFY["soa_main"], t)
                    modify_loop_config(FILES_TO_MODIFY["aos_loop"], g, p)
                    modify_loop_config(FILES_TO_MODIFY["soa_loop"], g, p)
                    
                    # 2. COMPILAR
                    log(f"   [BUILD] Compilando para {config_id}...")
                    subprocess.call("rm -rf out/ build/", shell=True)
                    run_command(f"sbatch -p {PARTITION} ./render-scripts/build.sh")
                    wait_for_jobs_to_finish()
                    
                    # 3. EJECUTAR ESCENARIOS
                    log(f"   [RUN] Lanzando ejecuciones...")
                    
                    for scene_num in SCENARIOS:
                        # Scripts TIEMPO
                        for arch in ["aos", "soa"]:
                            script_name = f"run_s{scene_num}_{arch}.sh"
                            log_name = f"{config_id}_S{scene_num}_{arch.upper()}_TIME.log"
                            run_command(f"sbatch -p {PARTITION} --output=\"{RESULTS_DIR}/{log_name}\" ./render-scripts/{script_name}")
                        
                        # Scripts ENERGIA
                        for arch in ["aos", "soa"]:
                            script_name = f"run_s{scene_num}_{arch}_energy.sh"
                            log_name = f"{config_id}_S{scene_num}_{arch.upper()}_ENERGY.log"
                            run_command(f"sbatch -p {PARTITION} --output=\"{RESULTS_DIR}/{log_name}\" ./render-scripts/{script_name}")
                    
                    wait_for_jobs_to_finish()

    except KeyboardInterrupt:
        log("\n[ABORT] Detenido por usuario.")
    finally:
        log("[CLEANUP] Restaurando archivos originales...")
        restore_files()
        log("[FIN] Automatizacion completada.")

if __name__ == "__main__":
    main()