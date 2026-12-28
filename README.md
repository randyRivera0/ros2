# Tutoriales y prácticas de ROS 2

Espacio de trabajo de ROS 2 Jazzy con ejemplos y prácticas de programación de robots en Python y C++.

## Contenido

- `hello_cpp` y `hello_python`: primeros nodos.
- `my_py_pkg` y `robot_news_cpp`: ejemplos de publicadores, suscriptores, servicios y parámetros.
- `my_msg`, `my_action` y `master_ros2_interface`: interfaces, mensajes y acciones.
- `master_ros2_pkg`: ejemplos de nodos en C++.
- `my_robot_bringup`: archivos de lanzamiento y configuración.
- `turtlesim_examples_pkg`: ejemplo con turtlesim.
- `brazo_3dof_description`: modelo URDF de un brazo y documentación de las actividades 9 y tarea 9.

## Compilación

En Ubuntu con ROS 2 Jazzy y las dependencias necesarias instaladas:

```bash
source /opt/ros/jazzy/setup.bash
colcon build
source install/setup.bash
```

Los paquetes pueden requerir dependencias adicionales de ROS. Para visualizar el brazo y conocer los comandos específicos, consulta su [documentación](src/brazo_3dof_description/README.md).
