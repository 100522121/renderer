"""
TESTS FUNCIONALES por equipo de Arq. Comp. Ivan, Marta, Ariana y Juan
"""
import subprocess # para ejecutar el render-aos y render-soa
import pathlib # para manejo de rutas
import math# para comparaciones de bits
import sys # para salida

def parse_ppm(path):
    """
    Funcion encargada de hacer un parse de el archivo ppm resultante
    """

    try:
        with open(path, 'r') as f:
            width = 0
            height = 0
            lines = []

            # Vamos a guardar las lineas útiles
            for line in f:
                if not line.startswith("#") and not line.strip() == "":
                    lines.append(line)
            
            # Vamos a ver que siga formato

            if lines[0].strip() != "P3":
                raise ValueError("El archivo no es un PPM formato P3")
            
            # Vamos a guardar las dimensiones
            dimensions = lines[1].strip().split()
            width = int(dimensions[0])
            height = int(dimensions[1])

            if width <= 0 or height <= 0:
                raise ValueError("dimensiones invalidas")

            # el 255 equivale al color maximko, lo vamos a comprobar
            max_color = int(lines[2].strip())
            if max_color != 255:
                raise ValueError("max color invalido")
            
            # Ahora vamos a guardar los pixeles
            pixels = []
            for line in lines[3:]:
                # Todas las lineas siguientes son pixeles
                pixel_values = line.strip().split()
                if len(pixel_values) != 3:
                    raise ValueError("pixel con cantidad invalida de valores")
                r, g, b = [int(v) for v in pixel_values] # los transformamos a enteros para poder operar

                for value in r,g,b:
                    if value<0 or value>255:
                        raise ValueError("valor de pixel invalido: <0 o >255")
                # r, g, b añadidos a pixels
                pixels.append((r,g,b))

            # Si ya tenemos todo y fue bien
            return (width, height, pixels)
        
    except FileNotFoundError:
        # si no encontramos el archivo
        print("No existe el archivo indicado")
        return None

def compare_ppm(ppm1, ppm2):
    """
    Funcion para poder compararlos dentro de los márgenes viables.
    ppm1, ppm2: tuplas (width, height, pixels) , ya parseadas
    """
    
    # Primero, se debe dar que las dimensiones sean las mismas

    if ppm1[0] != ppm2[0] or ppm1[1] != ppm2[1]:
        return False
    
    # Ahora, vamos a comparar todos los pixeles, veamos cual es la diferencia máx entre imágenes y la suma de errores cuadrados
    # esto lo queremos para calcular el error cuadrático medio

    max_diff = 0
    sum_squared_error = 0

    for i in range(len(ppm1[2])):
        # iteramos todos los pixeles
        pixel1= ppm1[2][i]
        pixel2= ppm2[2][i]

        diff = (abs(pixel1[0]-pixel2[0]) + abs(pixel1[1]-pixel2[1]) + abs(pixel1[2]-pixel2[2])) /3
        sum_squared_error += diff * diff # actualizamos la suma de cuadrados
        
    
    mse = math.sqrt(sum_squared_error / len(ppm1[2])) #error cuadratico medio


    if mse < 10:
        # datos dados en correos
        return True

    if mse > 10:
            print("El MSE = " + mse + " supera msemax = 10")
    return False

if __name__ == "__main__":
    # Definimos las rutas a los resultados de las ejecuciones, al bueno y al malo
    result_path = pathlib.Path("../s5_soa.ppm")
    reference_path = pathlib.Path("./references/s5-par.ppm")
    if compare_ppm(parse_ppm(result_path), parse_ppm(reference_path)):
        print("TEST SCENARIO 5 SOA: PASSED")
        sys.exit(0)
    else:
        print("TEST FALLIDO")
    
    