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
    Retorna: (bool, float) -> (aprobado/fallido, mse)
    """
    
    # Primero, se debe dar que las dimensiones sean las mismas

    if ppm1[0] != ppm2[0] or ppm1[1] != ppm2[1]:
        return False, -1.0
    
    # Ahora, vamos a comparar todos los pixeles, veamos cual es la diferencia máx entre imágenes y la suma de errores cuadrados
    # esto lo queremos para calcular el error cuadrático medio

    max_diff = 0
    sum_squared_error = 0

    for i in range(len(ppm1[2])):
        # iteramos todos los pixeles
        pixel1= ppm1[2][i]
        pixel2= ppm2[2][i]

        diff = (abs(pixel1[0]-pixel2[0]) + abs(pixel1[1]-pixel2[1]) + abs(pixel1[2]-pixel2[2])) /3
        if diff > max_diff:
            # encontramos una diferencia mayor
            max_diff = diff
            if max_diff > 150:
                print("El pixel " + str(i) + " supera max_dif = 150")
        sum_squared_error += diff * diff # actualizamos la suma de cuadrados
        
    
    mse = math.sqrt(sum_squared_error / len(ppm1[2])) #error cuadratico medio


    if max_diff < 150 and mse < 10:
        # datos dados en correos
        return True, mse

    if mse > 10:
            print("El MSE = " + str(mse) + " supera msemax = 10")
    return False, mse

def run_test(test_name, executable_path, config_path, scene_path, reference_path):
    """
    Funcion para ejecutar tests funcionales
    test_name: nombre del test
    executable_path: path al ejecutable a testear
    config_path: path al archivo de configuracion
    scene_path: path al archivo de escena
    reference_path: path al archivo ppm de referencia
    """

    # Queremos generar:

    output_path = pathlib.Path("ftest_output_" + test_name + ".ppm")

    # Ahora, queremos ejecutar:

    command = [str(executable_path), str(config_path), str(scene_path), str(output_path)]

    # Ejecutamos el comando
    try:
        result = subprocess.run(command, capture_output=True, text=True)
        if result.returncode != 0:
            # hubo un error en la ejecucion de NUESTRO programa
            print( test_name + " Test fallido: Fallo en la ejecucion del renderizador.")
            print("Error:", result.stderr)
            return False
    except Exception as e:
        # hubo un error al intentar ejecutar el renderizador con subprocess
        print(test_name + " Test fallido: Excepcion al ejecutar el renderizador")
        return False
    
    # ahora que lo hemos ejecutado, queremos hacer los parses para poder comprobar todo

    output_ppm = parse_ppm(output_path)
    reference_ppm = parse_ppm(reference_path)

    if output_ppm is None or reference_ppm is None:
        print(test_name +" Test fallido: No se pudo parsear alguno de los archivos PPM.")
        return False

    # ahora vamos a compararlos
    passed, mse = compare_ppm(output_ppm, reference_ppm)

    if passed:
        print(f"{test_name} Test aprobado. MSE: {mse:.4f}")
        return True
    else:
        print(test_name + " Test fallido: las imágenes no coinciden dentro de los márgenes aceptables.")
        print(f"{test_name} Test fallido. MSE: {mse:.4f}")
        return False

def run_negative_test(test_name, executable_path, args):
    """
    Función para ejecutar tests funcionales negativos.
    Un test negativo se considera "aprobado" si el programa falla como se espera.
    test_name: nombre del test
    executable_path: path al ejecutable a testear
    args: lista de argumentos para pasar al ejecutable
    """
    
    command = [str(executable_path)] + [str(arg) for arg in args]

    try:
        result = subprocess.run(command, capture_output=True, text=True)
        # Para un test negativo, el éxito es que el programa devuelva un código de error (distinto de 0)
        if result.returncode != 0:
            print(f"{test_name} Test aprobado: El renderizador falló como se esperaba.")
            return True
        else:
            # Si el programa se ejecuta sin errores, el test negativo ha fallado.
            print(f"{test_name} Test fallido: El renderizador se ejecutó correctamente cuando debía fallar.")
            return False
    except Exception as e:
        # Un error en la ejecución con subprocess indica un problema con el test en sí, no con el ejecutable
        print(f"{test_name} Test fallido: Excepción al intentar ejecutar el renderizador: {e}")
        return False

if __name__ == "__main__":
    # Definimos las rutas a los ejecutables y archivos necesarios
    # Rutas corregidas para tu entorno de compilación
    render_aos_path = pathlib.Path("../out/build/clang-tidy/aos/Debug/render-aos")
    render_soa_path = pathlib.Path("../out/build/clang-tidy/soa/Debug/render-soa")

    # Ahora los tests
    # Casos de prueba corregidos para que coincidan con los archivos existentes
    tests = [
        {
            "name": "Test_AOS_Scene1",
            "executable": render_aos_path,
            "config": pathlib.Path("configs/config1.txt"),
            "scene": pathlib.Path("scenes/scene1.txt"),
            "reference": pathlib.Path("references/s1-par.ppm")
        },
        {
            "name": "Test_SOA_Scene1",
            "executable": render_soa_path,
            "config": pathlib.Path("configs/config1.txt"),
            "scene": pathlib.Path("scenes/scene1.txt"),
            "reference": pathlib.Path("references/s1-par.ppm")
        },
        {
            "name": "Test_AOS_Scene2",
            "executable": render_aos_path,
            "config": pathlib.Path("configs/config2.txt"),
            "scene": pathlib.Path("scenes/scene2.txt"),
            "reference": pathlib.Path("references/s2-par.ppm")
        },
        {
            "name": "Test_SOA_Scene2",
            "executable": render_soa_path,
            "config": pathlib.Path("configs/config2.txt"),
            "scene": pathlib.Path("scenes/scene2.txt"),
            "reference": pathlib.Path("references/s2-par.ppm")
        },
        # añadir los tests 3 y 4 de la misma forma
        {
            "name": "Test_AOS_Scene3",
            "executable": render_aos_path,
            "config": pathlib.Path("configs/config3.txt"),
            "scene": pathlib.Path("scenes/scene3.txt"),
            "reference": pathlib.Path("references/s3-par.ppm")
        },
        {
            "name": "Test_SOA_Scene3",
            "executable": render_soa_path,
            "config": pathlib.Path("configs/config3.txt"),
            "scene": pathlib.Path("scenes/scene3.txt"),
            "reference": pathlib.Path("references/s3-par.ppm")
        },
        {
            "name": "Test_AOS_Scene4",
            "executable": render_aos_path,
            "config": pathlib.Path("configs/config4.txt"),
            "scene": pathlib.Path("scenes/scene4.txt"),
            "reference": pathlib.Path("references/s4-par.ppm")
        },
        {
            "name": "Test_SOA_Scene4",
            "executable": render_soa_path,
            "config": pathlib.Path("configs/config4.txt"),
            "scene": pathlib.Path("scenes/scene4.txt"),
            "reference": pathlib.Path("references/s4-par.ppm")
        }, {
            "name": "Test_AOS_Scene5",
            "executable": render_aos_path,
            "config": pathlib.Path("configs/config5.txt"),
            "scene": pathlib.Path("scenes/scene5.txt"),
            "reference": pathlib.Path("references/s5-par.ppm")
        },
        {
            "name": "Test_SOA_Scene5",
            "executable": render_soa_path,
            "config": pathlib.Path("configs/config5.txt"),
            "scene": pathlib.Path("scenes/scene5.txt"),
            "reference": pathlib.Path("references/s5-par.ppm")
        }
    ]
    
    # Definimos los tests negativos. Se asume que crearás estos archivos.
    negative_tests = [
        # Tests negativos para AOS
        {
            "name": "Test_Neg_AOS_Args_Insuficientes",
            "executable": render_aos_path,
            "args": ["configs/config1.txt"] # Solo 1 argumento en lugar de 3
        },
        {
            "name": "Test_Neg_AOS_Config_Inexistente",
            "executable": render_aos_path,
            "args": ["configs/no_existe.txt", "scenes/scene1.txt", "output.ppm"]
        },
        {
            "name": "Test_Neg_AOS_Scene_Inexistente",
            "executable": render_aos_path,
            "args": ["configs/config1.txt", "scenes/no_existe.txt", "output.ppm"]
        },
        {
            "name": "Test_Neg_AOS_Config_Malformed",
            "executable": render_aos_path,
            "args": ["configs/config_malformed.txt", "scenes/scene1.txt", "output.ppm"]
        },
        {
            "name": "Test_Neg_AOS_Scene_Malformed",
            "executable": render_aos_path,
            "args": ["configs/config1.txt", "scenes/scene_malformed.txt", "output.ppm"]
        },

        # ###############################################################
        # # LÍNEAS AÑADIDAS PARA TESTS NEGATIVOS DE SOA
        # ###############################################################
        {
            "name": "Test_Neg_SOA_Args_Insuficientes",
            "executable": render_soa_path,
            "args": ["configs/config1.txt", "scenes/scene1.txt"] # Solo 2 argumentos
        },
        {
            "name": "Test_Neg_SOA_Config_Inexistente",
            "executable": render_soa_path,
            "args": ["configs/no_existe.txt", "scenes/scene1.txt", "output.ppm"]
        },
        {
            "name": "Test_Neg_SOA_Scene_Inexistente",
            "executable": render_soa_path,
            "args": ["configs/config1.txt", "scenes/no_existe.txt", "output.ppm"]
        },
        {
            "name": "Test_Neg_SOA_Config_Malformed",
            "executable": render_soa_path,
            "args": ["configs/config_malformed.txt", "scenes/scene1.txt", "output.ppm"]
        },
        {
            "name": "Test_Neg_SOA_Scene_Malformed",
            "executable": render_soa_path,
            "args": ["configs/config1.txt", "scenes/scene_malformed.txt", "output.ppm"]
        }
    ]

    # vamos a ver si todos pasan
    all_passed = True
    print("\n--- EJECUTANDO TESTS FUNCIONALES POSITIVOS ---")
    for test in tests:
        passed = run_test(
            test["name"],
            test["executable"],
            test["config"],
            test["scene"],
            test["reference"]
        )
        if not passed:
            # se dio False como return al llamar a run_test
            all_passed = False

    all_negative_passed = True
    print("\n--- EJECUTANDO TESTS FUNCIONALES NEGATIVOS ---")
    for test in negative_tests:
        passed = run_negative_test(
            test["name"],
            test["executable"],
            test["args"]
        )
        if not passed:
            all_negative_passed = False

    print("\n--- RESUMEN DE LOS TESTS ---")
    if all_passed and all_negative_passed:
        print("Todos los tests funcionales (positivos y negativos) pasaron.")
        sys.exit(0)
    else:
        print("Algunos tests funcionales fallaron.")
        if not all_passed:
            print("  -> Fallaron tests positivos.")
        if not all_negative_passed:
            print("  -> Fallaron tests negativos.")
        sys.exit(1)
        