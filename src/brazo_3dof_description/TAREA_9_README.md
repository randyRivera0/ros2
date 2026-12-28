# Tarea 9: conversión de un modelo de Fusion a URDF para ROS 2

## Objetivo

Convertir un modelo diseñado en Autodesk Fusion a un paquete de descripción para ROS 2 y visualizarlo en RViz.

## Procedimiento

1. Acceder a Autodesk Fusion con una cuenta habilitada e instalar el programa en un equipo compatible.
2. Descargar el repositorio [Fusion 360 URDF Exporter for ROS 2](https://github.com/runtimerobotics/fusion360-urdf-ros2) y extraer su contenido.
3. En Fusion, abrir **Scripts and Add-Ins** con `Shift+S`. Añadir desde el equipo la carpeta `Fusion_URDF_Exporter_ROS2` y comprobar que aparece en la lista de scripts.
4. Modelar el robot con sus piezas como componentes y definir sus articulaciones. El componente raíz debe llamarse `base_link`; la guía del exportador detalla los requisitos de componentes y uniones.
5. Ejecutar el exportador para generar el paquete de descripción, con el modelo URDF y sus mallas.
6. Copiar el paquete generado a la carpeta `src` del espacio de trabajo de ROS 2. Compilarlo con `colcon build`, cargar el entorno y ejecutar el archivo de visualización incluido en el paquete.
7. En RViz, comprobar el modelo, sus marcos TF y el movimiento de las articulaciones.

## Resultados

Pendiente de realizar el diseño y la exportación en Fusion. En esta sección se incorporarán las capturas del modelo en Fusion, el paquete exportado y su visualización en RViz, junto con una descripción del robot y sus articulaciones.

## Referencia

Runtime Robotics. [Autodesk Fusion 360 to URDF for ROS 2](https://github.com/runtimerobotics/fusion360-urdf-ros2).
