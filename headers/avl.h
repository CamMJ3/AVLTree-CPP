#pragma once
#include "nodo.h"

using namespace std;

/** 
 * @file 
 * @brief Se define la estructura de datos para la implementación del árbol AVL.
 * @author Camila Andrea Jaimes Martínez.
 * @date 17-05-2026
 * 
 * @details Un árbol AVL es un árbol de búsqueda binaria autoequilibrado, es decir, mantienen una altura equilibrada
 * donde la diferencia entre las alturas de cualquiera de sus nodos, sea del subárbol izquierdo o derecho, es máxima de 1.
 * Mediante sus rotaciones a la derecha o izquierda, el adjuste de la posición de sus nodos facilita la implementación de
 * algoritmos de búsqueda e inserción.
 */

template <typename T>
class ArbolAvl
{
    private:
        Nodo<T>* raiz; ///< Nodo superior del árbol.

        int obtenerAltura(Nodo<T>* nodo) const; ///< Obtiene la altura de un nodo árbol.
        int obtenerFactBalance(Nodo<T>* nodo) const; ///< Obtiene la diferencia de alturas entre los subárboles izquierdo y derecho.

        Nodo<T>* rotacionDer(Nodo<T>* y); ///< Rota el árbol a la derecha (LL) debido a un nodo insertado a la izquierda (desbalanceo en la izquierda).
        Nodo<T>* rotacionIzq(Nodo<T>* x); ///< Rota el árbol a la izquierda (RR) debido a un nodo insertado a la derecha (desbalanceo en la derecha).

        Nodo<T>* insertarNodo(Nodo<T>* nodo, const T& dato); ///< Inserta un nuevo nodo al arbol con un valor asignado.
        void ordenIn(Nodo<T>* inicio) const; ///< Recorre los nodos del árbol en in-orden (subárbol izquierdo, raíz, subárbol derecho).
        void verArbol(Nodo<T>* inicio, int espacio) const; ///< Representa los nodos del árbol con una estructura visual.

        void eliminarArbol(Nodo<T>* inicio); ///< Traversa el arbol y elimina los nodos correspondientes a este.
    public:
        ArbolAvl(); ///< Constructor que inicializa la estructura de un árbol AVL vacío.
        ~ArbolAvl(); ///< Libera la memoria dinámica asignada a los elementos del árbol AVL.

        bool arbolVacio(); ///< Confirma si hay o no nodos existentes en el árbol.
        void insertarNodo(const T& dato); ///< Agrega un nuevo nodo con un valor determinado.
        void ordenIn() const; ///< Imprime el recorrido in-orden de los nodos del árbol.
        void verArbol() const; ///< Imprime la representación visual del árbol.
};

#include "../src/avl.cpp" 