# Laboratorio 1 - Complejidad de Algoritmos de Ord y Mult de Matrices
---
Nombre: Gabriel Toro Varela - 21486437-1 - P201

---
La tarea esta hecha tanto en C++ como en Python3, consiste en el reordenamiento de vectores a traves de distintos algoritmos y en la multiplicacion de matrices a traves de 2 metodos, para ello estan presentes los programas principales "sorting.cpp" y 
"matrix_multiplication.cpp" respectivamente, generando tablas con los valores,"plot_generator.py" tanto para el ordenamiento como para la multiplicacion, para la vista grafica de las tablas, existe tambien el respectivo makefile para la correcta ejecucion del experimento
y este ReadMe con las debidas consideraciones.


---
## Detalles:
La logica del programa es la siguiente:

```
(0)  algoritmos de ordenamiento/multiplicacion ya integrados
(1)  creo el vector/matriz desordenada de tamaño n
(2)  ejecuto el ordenamiento/multiplicacion de esta
(3)  muestro por pantalla tanto por tabla como por grafica el tiempo y memoria de cada algoritmo
```

En donde:

(0) se encuentra en el repositorio

(1) se encarga el main y la funcion random apropiada

(2) se encarga la funcion measure{Sort/Matrix}()

(3) se encarga la plot_generator.py

---
## Consideraciones
- El makefile, LAB1_Navarrete_Toro.cpp, makefile y la carpeta objetivo deben estar dentro de la misma carpeta al momento de run
- La carpeta a querer ordenar (objetivo) se debe llamar filesystem_root y no debe estar comprimida
- Para runear se debe utilizar "make run" en la direccion de la tarea (usuario@equipo:ruta_lab1$), utilizando ubuntu en la terminal del sistema
- Cualquier duda consultar con los integrantes de la creacion del programa
- Version Ubuntu: 24.04.3
- Version C++: C++14
