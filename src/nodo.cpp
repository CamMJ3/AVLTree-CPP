#include <iostream>
#include "nodo.h"

/** 
 * @file 
 * @brief Implementación del constructor de la plantilla Nodo.
 */

using namespace std;

/***********************************************************************/

/** 
 * @brief Inicializa el nodo con un valor, estableciendo sus punteros a nullptr.
 * @details Al inicializar el nodo, se le asigna un valor dado por el usuario, mientras
 * que los punteros al nodo izquierdo y derechos son establecidos a nullptr. Finalmente,
 * su altura será de 1 al utilizar un nivel del árbol.
 
 * @param dato Valor a guardar en el nodo.
 */

template <typename T>
Nodo<T>::Nodo(const T& dato)
{
    valor = dato;
    nodo_izq = nullptr;
    nodo_der = nullptr;
    altura = 1;
}