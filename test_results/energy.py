""" Parser para generar un fichero .csv con los datos de los .logs sobre la energía 
Su uso es: python3 energy.py nombreDeCarpetaConLosLogs """
import os, sys
import re, csv

# Nombre del CSV de salida
fichero_salida = 'resultados_energia.csv'

# Nombres de las cabeceras del CSV
cabeceras = ['layout', 'escenario', 'modo', 'n-threads', 'granularidad', 'energy-pkg', 'energy-ram']

def extraer_datos():
    """
    Verifica los argumentos de entrada, donde:
    sys.argv[0] es el nombre del script (parser.py)
    sys.argv[1] es el primer argumento (la carpeta)
    """
    if len(sys.argv) < 2:
        print("[ERROR]: Falta el nombre de la carpeta.")
        print("[Uso correcto]: python3 parser.py <nombre_carpeta>")
        return

    # Capturamos el nombre de la carpeta que pasaste
    carpeta_objetivo = sys.argv[1]

    # Verificamos si la carpeta realmente existe
    if not os.path.isdir(carpeta_objetivo):
        print(f"[ERROR]: La carpeta '{carpeta_objetivo}' no existe o no es un directorio válido.")
        return
    
    # Lista para guardar todas las filas procesadas
    datos_totales = []

    # Recorremos todos los ficheros de la CARPETA OBJETIVO
    for fichero_procesado in os.listdir(carpeta_objetivo):
        if fichero_procesado.endswith(".log"):
            # Procesamos el nombre del fichero en formato:
            # T016_G0_AUTO_S5_AOS_ENERGY.log
            patron = r"T(\d+)_G(\d+)_([A-Z]+)_S(\d+)_([A-Z]+)_ENERGY\.log"
            match = re.search(patron, fichero_procesado)
            
            if match:
                n_threads = int(match.group(1))
                granularidad = int(match.group(2))
                modo = match.group(3)        # AUTO / SIMPLE / STATIC
                escenario = match.group(4)   # S5
                layout = match.group(5)      # AOS / SOA
            else:
                print(f"[ERROR]: El fichero '{fichero_procesado}' no cumple el formato válido.")
                continue

            # Construimos la ruta completa del fichero_procesado (Carpeta + NombreFichero)
            ruta_completa = os.path.join(carpeta_objetivo, fichero_procesado)

            # Procesamos el contenido del fichero
            energy_pkg = "Indefinido"
            energy_ram = "Indefinido"
            
            try:
                with open(ruta_completa, 'r', encoding='utf-8') as f:
                    lineas = f.readlines()
                    
                    for linea in lineas:
                        linea_limpia = linea.strip()
                        if "power/energy-pkg" in linea_limpia:
                            energy_pkg = linea_limpia.split()[0]
                            
                        if "power/energy-ram" in linea_limpia:
                            energy_ram = linea_limpia.split()[0]
                            
            except Exception as e:
                print(f"Error leyendo {fichero_procesado}: {e}")
                continue

            # Guardamos los datos extraídos
            fila = {
                'layout': layout,
                'escenario': escenario,
                'modo': modo,
                'n-threads': n_threads,
                'granularidad': granularidad,
                'energy-pkg': energy_pkg,
                'energy-ram': energy_ram
            }
            datos_totales.append(fila)

    # Escribimos el fichero .CSV, que se guardará donde estemos ejecutando el script
    if datos_totales:
        try:
            with open(fichero_salida, mode='w', newline='', encoding='utf-8') as csvfile:
                writer = csv.DictWriter(csvfile, fieldnames=cabeceras, delimiter=';')
                writer.writeheader()
                writer.writerows(datos_totales)
                
            print("-" * 30)
            print(f"Se han procesado {len(datos_totales)} ficheros.")
            print(f"Fichero generado: {fichero_salida}")
        except IOError:
             print(f"[ERROR]: No se pudo escribir el fichero {fichero_salida}.")
    else:
        print("[ERROR]: No se encontraron ficheros .log válidos en la carpeta indicada.")

if __name__ == "__main__":
    extraer_datos()
