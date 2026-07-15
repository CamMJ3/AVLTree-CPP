#pragma once

/** 
 * @file 
 * @brief Se define la estructura de un nodo correspondiente al árbol AVL.
 * @author Camila Andrea Jaimes Martínez.
 * 
 * @details 
 */

template <typename T>
class Nodo
{
    public:
        T valor; ///< Valor asignado al nodo.
        Nodo<T>* nodo_izq; ///< Nodo correspondiente al subárbol o lado izquierdo.
        Nodo<T>* nodo_der; ///< Nodo correspondiente al subárbol o lado derecho.
        int altura; ///< Determina la altura del árbol AVL.

        Nodo(const T& dato); ///< Inicializa el nodo con un valor, estableciendo sus punteros a nullptr.
};

#include "../src/nodo.cpp" 