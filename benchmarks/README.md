# Evaluación de Rendimiento
Este directorio contiene los archivos y scripts necesarios para
evaluar el rendimiento de las implementaciones **AOS** y **SOA** del renderizador 3D.

---

## Escenarios de Benchmark

Se han definido tres niveles de carga para medir el rendimiento en diferentes condiciones:

- **benchmark_low_config.txt / benchmark_low_scene.txt**:  
  Configuración y escena simples, pocos objetos y resolución baja. Se espera un tiempo de ejecución rápido.  

- **benchmark_medium_config.txt / benchmark_medium_scene.txt**:  
  Configuración y escena intermedias, más objetos y mayor complejidad de materiales. Permite medir rendimiento en situaciones moderadas.  

- **benchmark_high_config.txt / benchmark_high_scene.txt**:  
  Configuración y escena complejas, con muchos objetos, materiales variados y resolución alta. Se espera que esta carga extrema de la aplicación resulte en un tiempo de ejecución más lento.

Cada archivo de configuración define parámetros como:
- Resolución de la imagen (`image_width`, `aspect_ratio`).  
- Parámetros de la cámara (`camera_position`, `camera_target`, `field_of_view`).  
- Número de muestras por píxel (`samples_per_pixel`).  
- Profundidad máxima de rebotes de rayos (`max_depth`).  
- Colores de fondo (`background_dark_color`, `background_light_color`).  

Cada archivo de escena define los objetos 3D (esferas, cilindros) y sus materiales (mate, metal, refractivo).

---

## Ejecución de Benchmarks
Para lanzar las evaluaciones en el clúster de Avignon:

```bash
sbatch evaluate.sh
