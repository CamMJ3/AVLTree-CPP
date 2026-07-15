# Árbol AVL (C++)

Implementación del algoritmo de un árbol AVL (búsqueda binaria de Adelson-Velsky y Landis) que modela su comportamiento de autobalanceo mediante el uso del factor de balanceo y los mecanismos de rotaciones simples o dobles de la estructura de nodos.

## Características
 
- Menú interactivo.
- Inserción de un nuevo nodo con un valor determinado.
- Visualizar el recorrido in-orden de los elementos del árbol.
- Ver la representación visual de los elementos del árbol.

## Estructura del proyecto
- doc/
    - html/
    - latex/
    - images/
        - Imágenes de resultados de pruebas.

- src/
    - nodo.cpp
    - avl.cpp
    - main.cpp

- headers/
    - nodo.h
    - avl.h

## Documentación
Toda la documentación ha sido generada con Doxygen.

Para visualizar: Diríjase a doc/html/index.html 
Posteriormente, abra con su navegador de preferencia.

Para visualizar todos los comentarios: Vaya a "Class Members", después seleccione "All".

O abra el archivo PDF "refman.pdf".

## Ejecución
- Usando comandos: Abra su terminal, y ejecute el siguiente código...

g++ src/main.cpp -Iheaders -o arbolAvl
./arbolAvl

## Autora
Camila Andrea Jaimes Martinez.

## Maestro
Manuel Balderas Victoria.

## Materia y Programa Académico
- Estructura de Datos (Aula).
- Ingeniería en Software y Minería de Datos (1er año).

## Fecha
Domingo 17 de Mayo, 2026.