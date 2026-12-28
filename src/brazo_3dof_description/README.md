# Actividad 9: modelado de un brazo robótico en URDF

## Objetivo

Modelar y visualizar en ROS 2 un brazo robótico de tres grados de libertad, formado por cuatro eslabones y tres articulaciones de rotación. Para describir su estructura se empleó URDF y para observar su movimiento se utilizó RViz.

## Descripción del modelo

El brazo se construyó con cuatro cuerpos rectangulares. Las dimensiones se expresan en metros y corresponden a los ejes x, y y z de cada eslabón.

| Eslabón | Dimensiones x × y × z (m) | Color |
|---|---|---|
| `link_1` | 0,2 × 0,1 × 1 | Azul |
| `link_2` | 0,1 × 0,2 × 2 | Naranja |
| `link_3` | 0,3 × 0,1 × 3 | Marrón |
| `link_4` | 0,1 × 0,3 × 1 | Amarillo |

En la posición inicial los eslabones se encuentran alineados verticalmente. El primero permanece fijo y los tres restantes se mueven mediante articulaciones rotacionales. La primera gira alrededor del eje Z; la segunda y la tercera lo hacen alrededor del eje Y.

## Estructura del archivo URDF

El archivo [brazo_3dof.urdf](urdf/brazo_3dof.urdf) contiene la descripción del robot. La etiqueta `<robot>` agrupa los elementos del modelo. Dentro de ella se definen `world`, que sirve como marco de referencia, y los cuatro eslabones `link_1` a `link_4`.

Cada eslabón incluye un bloque `<visual>` con una geometría `<box>` y un material de color. El bloque `<collision>` utiliza una caja de las mismas dimensiones para representar su volumen de colisión. En ambos casos, `<origin>` desplaza la caja la mitad de su altura para que el marco del eslabón quede en su extremo inferior.

Las uniones se definen mediante `<joint>`. La unión `base_fija` es de tipo `fixed` y conecta `world` con `link_1`. Las otras tres son de tipo `revolute`, por lo que permiten el giro de un eslabón respecto al anterior. En cada unión, `<parent>` y `<child>` identifican los eslabones conectados; `<origin>` establece la posición de la articulación con respecto al padre; `<axis>` indica el eje de giro, y `<limit>` establece los límites de posición, esfuerzo y velocidad.

| Articulación | Eslabón padre → hijo | Posición xyz respecto al padre (m) | Eje |
|---|---|---|---|
| `base_fija` | `world` → `link_1` | 0, 0, 0 | Fija |
| `articulacion_1` | `link_1` → `link_2` | 0, 0, 1 | Z |
| `articulacion_2` | `link_2` → `link_3` | 0, 0, 2 | Y |
| `articulacion_3` | `link_3` → `link_4` | 0, 0, 3 | Y |

Las tres articulaciones móviles tienen límites de −1,57 a 1,57 radianes. Se asignaron valores de esfuerzo de 10 y velocidad de 1 para completar la descripción de las uniones. El modelo se usa para visualizar la cinemática; no incluye propiedades de masa ni inercia para una simulación dinámica.

![Captura del archivo URDF en el editor](documentacion/captura_xml.jpg)

*Figura 1. Fragmento del archivo URDF en el editor.*

## Árbol de transformaciones TF

El árbol de transformaciones sigue la cadena `world → link_1 → link_2 → link_3 → link_4`. La transformación entre `world` y `link_1` es fija. Las otras dependen de los valores de las tres articulaciones, por lo que cambian cuando se mueven los deslizadores.

![Diagrama del árbol TF del brazo](documentacion/arbol_tf.png)

*Figura 2. Relación entre los marcos de referencia y las articulaciones del brazo.*

## Configuración y visualización en RViz

El archivo URDF se cargó mediante `robot_state_publisher`, que publica la descripción y las transformaciones del robot. Para controlar las articulaciones se empleó `joint_state_publisher_gui`.

En RViz se configuró `world` como **Fixed Frame**. Se añadió el elemento **RobotModel**, con `/robot_description` como tópico de descripción, y se activó **TF** para mostrar los marcos. Al modificar los tres deslizadores se observó el cambio de posición de los eslabones. La siguiente imagen muestra el modelo con las articulaciones en distintas posiciones.

![Brazo visualizado en RViz y controles de articulaciones](documentacion/rviz_brazo.jpg)

*Figura 3. Visualización del brazo y controles de sus tres articulaciones.*

## Validación y ejecución

La estructura del modelo se verificó con `check_urdf`, que reconoció `world` como raíz y los cuatro eslabones en la cadena. Para compilar y ejecutar el paquete desde el espacio de trabajo se utilizan los siguientes comandos:

```bash
cd ~/ros2_tutorials
source /opt/ros/jazzy/setup.bash
colcon build --packages-select brazo_3dof_description
source install/setup.bash
ros2 launch brazo_3dof_description visualizar.launch.py
```

La comprobación del archivo se realiza con:

```bash
check_urdf src/brazo_3dof_description/urdf/brazo_3dof.urdf
```

## Conclusión

Se obtuvo un modelo URDF de cuatro eslabones conectados mediante tres articulaciones rotacionales. La visualización en RViz permitió comprobar la estructura del brazo y observar cómo cambian las transformaciones al modificar los valores articulares.
