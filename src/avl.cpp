#include <iostream>
#include <algorithm>
#include "avl.h"

/** 
 * @file 
 * @brief Implementación de de los constructores y métodos de la plantilla BúsquedaBin.
 */

using namespace std;

/***********************************************************************/

/** 
 * @brief Obtiene la altura de un nodo árbol.
 * @details Devuelve la altura almacenada en su atributo altura, dado el caso que el nodo
 * seleccionado no esté establecido como nullptr. 
 * @param nodo Puntero al nodo específico del que se desea conocer la altura.
 */

template <typename T>
int ArbolAvl<T>::obtenerAltura(Nodo<T>* nodo) const
{
    if (nodo == nullptr)
    {
        return 0;
    }
    
    return nodo->altura;
} 

/***********************************************************************/

/** 
 * @brief Obtiene la diferencia de alturas entre los subárboles izquierdo y derecho.
 * @details Para calcular el factor de balance del arbol AVL, se resta la altura del 
 * subárbol derecho de la altura del subárbol izquiero, es decir, IZQ - DER.
 * 
 * El rango de equilibro es [-1, 1].
 * - Si de la diferencia que se obtiene es de menos de -1, el subárbol derecho está cargado o desbalanceado.
 * - Si de la diferencia que se obtiene es de más de 1, el subárbol izquierdo está cargado o desbalanceado.
 *  @param nodo Puntero al nodo específico del que se basa el factor de balance.
 */

template <typename T>
int ArbolAvl<T>::obtenerFactBalance(Nodo<T>* nodo) const
{
    if (nodo == nullptr)
    {
        return 0;
    }

    return obtenerAltura(nodo->nodo_izq) - obtenerAltura(nodo->nodo_der);
}

/***********************************************************************/

/** 
 * @brief Rota el árbol a la derecha (LL) debido a un nodo insertado a la izquierda (desbalanceo en la izquierda).
 * @details La raíz del árbol se encuentra en un desbalance debido a una inserción el subárbol izquierdo que causa
 * que el nodo principal esté cargado a la izquierda y que su hijo izquierdo también esté cargado a la izquierda.
 * El árbol hace la rotación a la derecha para que el hijo izquierdo sea la nueva raíz del árbol y que el nodo
 * donde se descubrió el desbalance sea desplazado al subárbol derecho.
 * 
 * Finalmente, sus alturas son calculadas nuevamente, sumando 1 (la altura del nodo) a la altura máxima del árbol.
 * @param y Puntero al nodo donde se encuentra el desbalance (la raíz del subárbol) = su factor de balance es más de 1.
 */

template <typename T>
Nodo<T>* ArbolAvl<T>::rotacionDer(Nodo<T>* y)
{
    Nodo<T>* x = y->nodo_izq;
    Nodo<T>* T2 = x->nodo_der;

    x->nodo_der = y;
    y->nodo_izq = T2;

    y->altura = 1 + max(obtenerAltura(y->nodo_izq), obtenerAltura(y->nodo_der));
    x->altura = 1 + max(obtenerAltura(x->nodo_izq), obtenerAltura(x->nodo_der));

    return x;
}

/***********************************************************************/

/** 
 * @brief Rota el árbol a la izquierda (RR) debido a un nodo insertado a la derecha (desbalanceo en la derecha).
 * @details La raíz del árbol se encuentra en un desbalance debido a una inserción el subárbol derecho que causa
 * que el nodo principal esté cargado a la derecha y que su hijo derecho también esté cargado a la derecha.
 * El árbol hace la rotación a la izquierda para que el hijo derecho sea la nueva raíz del árbol y que el nodo
 * donde se descubrió el desbalance sea desplazado al subárbol izquierdo.
 * 
 * Finalmente, sus alturas son calculadas nuevamente, sumando 1 (la altura del nodo) a la altura máxima del árbol.
 * @param x Puntero al nodo donde se encuentra el desbalance (la raíz del subárbol) = su factor de balance es menos de -1.
 */

template <typename T>
Nodo<T>* ArbolAvl<T>::rotacionIzq(Nodo<T>* x)
{
    Nodo<T>* y = x->nodo_der;
    Nodo<T>* T2 = y->nodo_izq;

    y->nodo_izq = x;
    x->nodo_der = T2;

    x->altura = 1 + max(obtenerAltura(x->nodo_izq), obtenerAltura(x->nodo_der));
    y->altura = 1 + max(obtenerAltura(y->nodo_izq), obtenerAltura(y->nodo_der));

    return y;
} 
/***********************************************************************/

/** 
 * @brief Inserta un nuevo nodo al arbol con un valor asignado.
 * @details Se inserta el nodo mediante un método recursivo que determina a que lado del árbol
 * deberá ser enlazado, es decir, si el nuevo nodo es menor al valor de la raíz actual, entonces 
 * se insertará en el lado izquierdo, de lo contrario, en el derecho. Dado a que un árbol AVL
 * se mantiene autoequilibrado, la inserción de un nuevo nodo, con un valor asignado, está dado por
 * los siguientes casos.
 * 
 * Si el factor de balance es de más de 1 (carga en el subárbol izquierdo)...
 *
 * - Caso LL = Tanto el nodo desbalanceado del subárbol izquierdo como su hijo izquierdo se encuentran desaquilibrados,
 * por lo que se rota el árbol a la derecha.
 * - Caso LR = El nodo con desbalanceo tiene carga en el lado izquierda, pero su hijo izquierdo
 * también tiene carga a la derecha. Se hace primero la rotación a la izquierda en el hijo izquierdo
 * del nodo desaquilibrado y después se hace la rotación a la derecha en el nodo desaquilibrado.
 * 
 * Si el factor de balance es de menos de -1 (carga en el subárbol izquierdo)...
 * 
 * - Caso RR = Tanto el nodo desbalanceado del subárbol derecho como su hijo derecho se encuentran desaquilibrados,
 * por lo que se rota el árbol a la izquierda.
 * - Caso RL = El nodo con desbalanceo tiene carga en el lado derecho, pero su hijo derecho
 * también tiene carga a la izquierda. Se hace primero la rotación a la derecha en el hijo derecho
 * del nodo desaquilibrado y después se hace la rotación a la izquierda en el nodo desaquilibrado.
 * 
 * @param nodo Puntero al nodo actual del árbol.
 * @param dato Valor a guardar en el nuevo nodo.
 */

template <typename T>
Nodo<T>* ArbolAvl<T>::insertarNodo(Nodo<T>* nodo, const T& dato)
{
    if (nodo == nullptr)
    {
        return new Nodo<T>(dato);
    }

    if (dato < nodo->valor)
    {
        nodo->nodo_izq = insertarNodo(nodo->nodo_izq, dato);
    }
    else if (dato > nodo->valor)
    {
        nodo->nodo_der = insertarNodo(nodo->nodo_der, dato);
    }
    else
    {
        return nodo;
    }

    nodo->altura = 1 + max(obtenerAltura(nodo->nodo_izq), obtenerAltura(nodo->nodo_der));
    int fact_balance = obtenerFactBalance(nodo);

    if (fact_balance > 1)
    {
        if (obtenerFactBalance(nodo->nodo_izq) >= 0)
        {
            return rotacionDer(nodo); ///< Caso LL (Rotación simple a la derecha).
        }
        else
        {
            nodo->nodo_izq = rotacionIzq(nodo->nodo_izq);
            return rotacionDer(nodo); ///< Caso LR (Rotación doble izquierda-derecha).
        }
    }

    if (fact_balance < -1)
    {
        if (obtenerFactBalance(nodo->nodo_der) <= 0)
        {
            return rotacionIzq(nodo); ///< Caso RR (Rotación simple a la izquierda).
        }
        else
        {
            nodo->nodo_der = rotacionDer(nodo->nodo_der);
            return rotacionIzq(nodo); ///< Caso RL (Rotación doble derecha-izquierda)
        }
    }

    return nodo;
}

/***********************************************************************/

/** 
 * @brief Recorre los nodos del árbol en in-orden (subárbol izquierdo, raíz, subárbol derecho).
 * @details Traversa el árbol, mediante un método recursivo, e imprime los nodos del árbol de tal modo
 * que primero imprime los nodos del subárbol izquierdo, después la raíz actual del árbol, y finalmente, 
 * los nodos del subárbol derecho.
 * @param inicio Puntero al nodo del cual se inicia el recorrido.
 */

template <typename T>
void ArbolAvl<T>::ordenIn(Nodo<T>* inicio) const
{
    if (inicio != nullptr)
    {
        ordenIn(inicio->nodo_izq);
        cout << inicio->valor << "  ";
        ordenIn(inicio->nodo_der);
    }
}

/***********************************************************************/

/** 
 * @brief Representa los nodos del árbol con una estructura visual.
 * @details Traversa los nodos del árbol en un orden inverso modificado (derecha-raíz-izquierda)
 * mediante un método recursivo. Incrementa el margen de tabulación (espacios en blanco) según los
 * niveles del árbol, lo que permite rotar el árbol 90 grados a la izquierda para ver la estructura  
 * gráfica del árbol, incluyendo su raíz y los subarboles izquierdo y derecho.
 * @param inicio Puntero al nodo del cual comienza el recorrido.
 */

template <typename T>
void ArbolAvl<T>::verArbol(Nodo<T>* inicio, int espacio) const
{
    if (inicio == nullptr)
    {
        return;
    }

    espacio += 8;

    verArbol(inicio->nodo_der, espacio);
    cout << endl;

    for (int i = 8; i < espacio; i++)
    {
        cout << "  ";
    }

    cout << inicio->valor << endl;
    verArbol(inicio->nodo_izq, espacio);
}

/***********************************************************************/

/** 
 * @brief Traversa el arbol y elimina los nodos correspondientes a este.
 * @details Si en el árbol se encuentran nodos existentes, se traversa sobre los
 * elementos del árboles y se elimina la memoria asignada a todos sus nodos, incluyendo
 * los nodos de los subárboles izquierdo y el derecho, y finalmente, la raíz.
 * @param inicio Puntero al nodo del cual comienza el recorrido.
 */

template <typename T>
void ArbolAvl<T>::eliminarArbol(Nodo<T>* inicio)
{
    if (inicio != nullptr)
    {
        eliminarArbol(inicio->nodo_izq);
        eliminarArbol(inicio->nodo_der);
        delete inicio;
    }
}

/***********************************************************************/

/** 
 * @brief Constructor que inicializa la estructura de un árbol AVL vacío.
 * @details La raíz del árbol se inicializa como nullptr, lo cual indica que
 * está vacío.
 */

template <typename T>
ArbolAvl<T>::ArbolAvl()
{
    raiz = nullptr;
}

/***********************************************************************/

/** 
 * @brief Libera la memoria dinámica asignada a los elementos del árbol AVL.
 * @details Utilizando la función privada para la eliminación de nodos, se logra
 * liberar los recursos asignados a la estructura de datos del árbol.
 */

template <typename T>
ArbolAvl<T>::~ArbolAvl()
{
    eliminarArbol(raiz);
}

/***********************************************************************/

/** 
 * @brief  Confirma si hay o no nodos existentes en el árbol.
 * @details Si el árbol está vacío, regresa verdadero, de lo contrario, regresa
 * falso.
 */

template <typename T>
bool ArbolAvl<T>::arbolVacio()
{
    return raiz == nullptr;
}

/***********************************************************************/

/** 
 * @brief  Agrega un nuevo nodo con un valor determinado.
 * @details Inserta un nuevo nodo, que guarda un valor, al árbol, utilizando la función
 * privada de inserción. Si el árbol se llega a desbalancear, se actualiza el puntero de
 * la raiz al nuevo nodo principal de la estructura, junto con la inserción del nodo.
 * @param x Ea
 */

template <typename T>
void ArbolAvl<T>::insertarNodo(const T& dato)
{
    raiz = insertarNodo(raiz, dato);
}

/***********************************************************************/

/** 
 * @brief Imprime el recorrido in-orden de los nodos del árbol.
 * @details Utilizando la función privada para el recorrido in-orden, la consola
 * imprime los elementos y la raíz del árbol siguiendo dicho orden.
 * @param x Ea
 */

template <typename T>
void ArbolAvl<T>::ordenIn() const
{
    ordenIn(raiz);
}

/***********************************************************************/

/** 
 * @brief Imprime la representación visual del árbol.
 * @details Utilizando la función privada de visualización del árbol, la consola
 * imprime la representación gráfica de los elementos y la raíz del árbol.
 * @param x Ea
 */

template <typename T>
void ArbolAvl<T>::verArbol() const
{
    verArbol(raiz, 0);
}
