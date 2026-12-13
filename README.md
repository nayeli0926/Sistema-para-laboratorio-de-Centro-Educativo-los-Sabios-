# Sistema para laboratorio de Centro Educativo los Sabios
Programa en C++ para gestionar el registro, asignación, liberación, reporte de daños, reparación y consulta de equipos del laboratorio del Centro Educativo Los Sabios.
## Presentación
- **Estudiante:** Nayelis Frías Previris.
- **Matrícula:** 2024-3453.
- **Maestro:** Gamalier Reyes del Carmen.

## Descripción del Programa
Este programa desarrollado en C++ permite administrar las computadoras de un laboratorio en el Centro Educativo Los Sabios de manera ordenada y controlada. El sistema solicita registrar una cantidad mínima de equipos (al menos 3), pide el código, la marca y la memoria RAM de cada computadora (validando que la RAM sea mayor que 0), y despliega un menú interactivo para asignar equipos, liberarlos, reportar daños, repararlos, actualizar su memoria RAM y consultar la información de un equipo o de todo el inventario.

## Datos de entrada
El programa pide que ingrese los siguientes datos:
- Cantidad de computadoras a registrar (mínimo 3).
- Código, marca y memoria RAM (en GB, mayor que 0) de cada equipo.
- Opción del menú principal (1 a 8).
- Número del equipo sobre el cual se desea realizar la acción seleccionada.
- Nuevo valor de memoria RAM (mayor que 0) al actualizar un equipo.

## Proceso
- Solicita la cantidad inicial de computadoras y valida que sea al menos 3.
- Registra cada computadora en un (vector) solicitando código, marca y memoria RAM válida.
- Muestra el menú principal y lee la opción elegida validando que esté dentro del rango permitido.
- Aplica las reglas de estado según la operación seleccionada: permite asignar solo si está disponible y no dañado; permite liberar solo si estaba asignado; al reportar daño marca el equipo como dañado y no disponible; al reparar restaura su estado para que vuelva a estar disponible; y permite actualizar la RAM con un valor positivo.
- Permite consultar los datos de un equipo específico o listar todos los equipos registrados hasta salir con la opción 8.

## Datos de salida
Al ejecutarse, el programa muestra en pantalla:
- Confirmaciones y mensajes de estado al registrar, asignar, liberar, reportar daño, reparar o actualizar la memoria RAM de un equipo.
- Mensajes de validación o bloqueo cuando se intenta asignar un equipo dañado o ya ocupado, liberar uno disponible, reportar uno ya dañado o ingresar datos inválidos.
- La información detallada de un equipo seleccionado o el listado completo de los equipos registrados en el laboratorio.
- El mensaje de despedida al cerrar el ciclo con la opción 8.


## Capturas de la ejecución del programa

Primer escenario: Donde nos pide el registro inicial de al menos tres computadoras para el laboratorio del Centro Educativo Los Sabios, indicamos que vamos a registrar tres equipos, ingresamos EQ-001 (HP de 8 GB), EQ-002 (Lenovo de 16 GB) y EQ-003 (Acer de 16 GB), se muestra el menú principal y seleccionamos la opción 1.   
<img width="1600" height="816" alt="image" src="https://github.com/user-attachments/assets/67b0e566-ac8f-46c4-ac52-51c2dc2df51e" />

Segundo escenario: Donde continuamos desde la opción 1 que habíamos elegido, seleccionamos el equipo 1 (EQ-001) y el sistema nos confirma que quedó asignado correctamente, luego vuelve el menú, elegimos la opción 3 para reportar daño, marcamos el equipo 2 (EQ-002) y nos indica que el daño quedó reportado y que el equipo no estará disponible hasta ser reparado.
<img width="1578" height="808" alt="image" src="https://github.com/user-attachments/assets/6831cf19-482a-4812-b88d-eaf2847a78da" />

Tercer escenario: Donde desde el menú intentamos asignar nuevamente seleccionando la opción 1 y marcando el equipo 2 (EQ-002), pero el sistema bloquea la acción y nos avisa que no se puede asignar porque está reportado como dañado; luego vuelve el menú, elegimos la opción 8 para salir y muestra el mensaje de despedida.
<img width="1600" height="848" alt="image" src="https://github.com/user-attachments/assets/51160bb1-a4ed-471b-acd5-fa2f311aebf0" />
