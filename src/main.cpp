#include <iostream> 
#include "avl.h"

/** 
 * @file 
 * @brief busqueda binaria
 *
 * @details Las opciones son las siguientes:
 * - 1) Inserción de un nuevo nodo con un valor determinado.
 * - 2) Visualizar el recorrido in-orden de los elementos del árbol.
 * - 3) Ver la representación visual de los elementos del árbol.
 * - 4) Salir del programa.
 */

int menu();

using namespace std;

int main()
{
    ArbolAvl<int> arbol; ///< Instancia la clase ArbolAVl para elementos de tipo "int".

    while (true)
	{
		switch (menu())
		{
        case 1:
        {
            int dato;
            cout <<  "\nIngrese el dato a guardar en el nuevo nodo: "; 
            cin >> dato;

            arbol.insertarNodo(dato);
            cout << "\n¡Se ha insertado el nodo correctamente!";
            break;
        }
		case 2:
        {
            if (arbol.arbolVacio())
            {
                cout << "\nNo hay nodos en el árbol.";
                break;
            }; 

            cout << "\n---> Recorrido in-orden del árbol AVL...\n";
            arbol.ordenIn();
			break;
        }
		case 3:
        {
            if (arbol.arbolVacio())
            {
                cout << "\nNo hay nodos en el árbol.";
                break;
            }; 

            cout << "\n---> Representación visual del árbol AVL...\n";
            arbol.verArbol();
            break;
        }
        case 4:
        {
			cout << "\nSaliendo del programa...";
			exit(0);
			break;
        }
        }
    }
}

/***********************************************************************/

/** 
 * @brief Menú del programa que maneja el input (aportación) del usuario.
 *
 * @details Devuelve una opción a la función main().
 */

int menu()
{
    int opcion;
	do
	{
		cout << "\n\n-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_ ¡ MENÚ ! -_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_";
        cout << "\n\n-------> ¡Árbol AVL!\n";
        cout << "1) Insertar un nuevo nodo.\n";
		cout << "2) Visualizar el recorrido in-orden del árbol.\n";
		cout << "3) Ver la representación visual del árbol.\n";
        cout << "4) Salir del programa.\n";
		cout << "\n--> Seleccione una opción: ";
		cin >> opcion;
	} while (opcion < 1 || opcion > 4);
	return opcion;
}

/***********************************************************************/

/** 
 * @page Análisis
 * @brief Reflexión teórica y Análisis comparativo del programa 
 * 
 * @section Cuestiones
 * 
 * En este apartado se responden las siguientes cuestiones...
 * 
 * 1) Explique el factor de equilibrio (balance factor) y cómo se utiliza para disparar las rotaciones.
 * 
 * 2) Describa la diferencia de rendimiento entre un ABB desbalanceado O(n) y un AVL balanceado O(log n).
 * 
 * @section fact_balance Uso del factor de balance (balance factor)
 * 
 * 1) El factor de equilibrio, para un nodo específico, hace referencia a la diferencia de álturas entre su subárbol izquierdo y su
 * subárbol derecho, lo cual a su vez permite determinar si el árbol AVL se encuentra en equilibrio o necesita de una rotación.
 * Dado el caso que el factor de equilibrio sea igual a 0, el árbol se encuentra perfectamente equilibrado. De lo contrario, se presentan
 * tres casos:
 * 
 * - Si el factor de balance es igual a 1, está cargado en el lado izquierdo.
 * - Si es factor de balance es igual a -1, está cargado en el lado derecho.
 * - Si el factor de balance no se encuentra en el rango de [-1, 1], el árbol rotará según el lado más pesado.
 * 
 * Es a partir del factor de balance que se siguen las rotaciones de LL, LR, RR, RL, que se muestran a continuación:
 * 
 * - Caso LL = Tanto el nodo desbalanceado del subárbol izquierdo como su hijo izquierdo se encuentran desaquilibrados,
 * por lo que se rota el árbol a la derecha.
 * 
 * - Caso LR = El nodo con desbalanceo tiene carga en el lado izquierda, pero su hijo izquierdo
 * también tiene carga a la derecha. Se hace primero la rotación a la izquierda en el hijo izquierdo
 * del nodo desaquilibrado y después se hace la rotación a la derecha en el nodo desaquilibrado.
 * 
 * - Caso RR = Tanto el nodo desbalanceado del subárbol derecho como su hijo derecho se encuentran desaquilibrados,
 * por lo que se rota el árbol a la izquierda.
 * 
 * - Caso RL = El nodo con desbalanceo tiene carga en el lado derecho, pero su hijo derecho
 * también tiene carga a la izquierda. Se hace primero la rotación a la derecha en el hijo derecho
 * del nodo desaquilibrado y después se hace la rotación a la izquierda en el nodo desaquilibrado.
 * 
 * @section dif_rend Diferencia en rendimientos entre un árbol ABB y un árbol AVL
 * 
 * 2) Primero, se debe tomar en cuenta la complejidad algorítmica de ambos árboles.
 * 
 * - Un árbol binario de búsqueda (ABB) normal tiene una complejidad algorítmica de O(n).
 * - Un árbol AVL (de Aldelson-Velsky y Landis) tiene una complejidad algorítmica de O(log n).
 * 
 * Un ABB inserta los nodos sin un algoritmo que evalúe el balanceo de la estructura a partir de un factor de balanceo,
 * debido a esto, la posibilidad de crear una estructura similar a una lista ligada se vuelve certera, ya que si se insertan
 * nodos siempre mayores o menores al nodo raíz, un único lado del árbol se expanderá considerablemente. De aquí se encuentra
 * la razón de su complejidad O(n) en el caso que se desea buscar un dato al final de la estructura, que implica recorrerla 
 * completamente (peor de los casos).
 * 
 * Un arbol AVL, gracias al uso del factor de balanceo y las rotaciones simples o dobles, asegura que la diferencia de alturas
 * entre ambos subárboles no supere el rango aceptable de [-1, 1], sin embargo, el factor de balanceo más deseado es de 0. En
 * cualquier caso de inserción, el árbol se autoequilibra, actualizando el nodo raíz del árbol con las rotaciones que se realicen.
 * Dado el caso de hacer una búsqueda, este proceso se facilita a buscar en único lado del árbol basándose en el nodo raíz, lo que
 * la categoriza con una complejidad O(log n) en el peor de los casos.
 */

/***********************************************************************/

/** 
 * @page Pruebas
 * @brief Ejecución del programa
 * @section pruebas_dijkstra Resultados de Pruebas
 * 
 * Las siguientes imágenes muestran la ejecución exitosa del programa correspondiente
 * al algoritmo de Búsqueda Binaria, el cual tiene las funciones de...
 * 
 * - 1) Inserción de un nuevo nodo con un valor determinado.
 * - 2) Visualizar el recorrido in-orden de los elementos del árbol.
 * - 3) Ver la representación visual de los elementos del árbol.
 * 
 * El primer caso corresponde a un árbol AVL cuyos datos varían entre números pequeños hasta
 * números grandes, lo que permite observar su autobalanceo apropiado.
 * 
 * \image latex avl1part1.png "Ejecución del programa del AVL (Parte 1)"
 * \image html avl1part1.png
 * 
 * \image latex avl1part2.png "Ejecución del programa del AVL (Parte 2)"
 * \image html avl1part2.png
 * 
 * \image latex avl1part3.png "Ejecución del programa del AVL (Parte 3)"
 * \image html avl1part3.png
 * 
 * \image latex avl1part4.png "Ejecución del programa del AVL (Parte 4 - Final)"
 * \image html avl1part4.png
 * 
 * El segundo caso corresponde al reto de comparación entre un árbol binario de búsqueda normal y un árbol AVL.
 * Las primeras imágenes muestran la inserción de los números de prueba (de 1 a 10) en un árbol binario de búsqueda
 * normal a partir de un simulador en la web por la Universidad de San Francisco (para una mejor visualización gráfica)
 * y después los mismos números se insertarán en el programa del árbol AVL actual.
 * 
 * --> Link del simulador: https://www.cs.usfca.edu/~galles/visualization/BST.html
 * 
 * El factor de balanceo del árbol AVL previene que la diferencia de alturas salga del rango [-1, 1], por lo que en lugar de
 * que "1" sea el nodo raíz como en el caso del ABB, el AVL rota el árbol de tal manera que "4" será el nodo raíz.
 * 
 * \image latex abbsim.png "Simulación gráfica de un ABB (Universidad de San Francisco)"
 * \image html abbsim.png
 * 
 * \image latex avl2part1.png "Ejecución del reto en el programa del AVL (Parte 1)"
 * \image html avl2part1.png
 * 
 * \image latex avl2part2.png "Ejecución del reto en el programa del AVL (Parte 2)"
 * \image html avl2part2.png
 * 
 * \image latex avl2part3.png "Ejecución del reto en el programa del AVL (Parte 3)"
 * \image html avl2part3.png
 * 
 * \image latex avl2part4.png "Ejecución del reto en el programa del AVL (Parte 4 - Final)"
 * \image html avl2part4.png
 */

/***********************************************************************/

 /** 
 * @page Bibliografía 
 * @brief Fuentes consultadas
 * 
 * Las fuentes consultadas (en formato APA) para la realización de este programa fueron...
 * 
 * 1) DSA AVL trees. (s/f). W3schools.com. Recuperado el 18 de mayo de 2026, de https://www.w3schools.com/dsa/dsa_data_avltrees.php
 * 
 * 2) Woltmann, S. (2021, agosto 31). AVL tree (+ java code examples). HappyCoders.Eu; HappyCoders GmbH. https://www.happycoders.eu/algorithms/avl-tree-java/
 */