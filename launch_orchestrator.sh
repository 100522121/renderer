#!/bin/bash
#SBATCH --job-name=orchestrator_py  # Nombre del trabajo maestro
#SBATCH --output=orchestrator.log   # Log global de la automatización
#SBATCH --error=orchestrator.err    # Log de errores de la automatización

set -e

# Definir directorio de trabajo
PROJECT_DIR=$SLURM_SUBMIT_DIR
cd $PROJECT_DIR

# Cargar módulos si es necesario (descomenta si python3 no está por defecto)
# module load python/3.x 

echo "=== INICIANDO ORQUESTADOR EN NODO DE CÓMPUTO ==="
echo "Nodo maestro: $(hostname)"
echo "Fecha inicio: $(date)"

# Asegurar permisos
chmod +x automate_tests.py

# Parchear el script de python automáticamente para evitar el bucle infinito
# (Esto cambia la linea squeue para filtrar solo jobs de build y run)
sed -i 's/squeue -u {USER} -h"/squeue -u {USER} -h -n build,s5-soa,s5-aos"/' automate_tests.py

# Ejecutar el script de Python
# -u hace que el output de python no tenga buffer (se escriba al momento en el .log)
python3 -u automate_tests.py

echo "=== ORQUESTADOR FINALIZADO ==="
echo "Fecha fin: $(date)"