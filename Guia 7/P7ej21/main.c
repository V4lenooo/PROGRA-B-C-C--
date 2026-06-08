/*Dado un árbol binario que proviene de la transformación de un bosque,
a) hallar la cantidad de árboles del bosque que tenían altura al menos K (dato de entrada)
b) generar un arreglo con la clave mayor de cada uno de los árboles que conforman el bosque.
c) verificar que todos los árboles contengan al menos un nodo de grado Q (dato de entrada).*/

/* Árbol 1 (T1)       Árbol 2 (T2)         Árbol 3 (T3)
       5                  8                    15
      / \                 |                  / | \
    10   3                2                 4  6  7
    |                                       |
    1                                       9
                                            |
                                           12*/

#include <stdio.h>
#include <stdlib.h>
#include "arboles.h"

int altura(arbol );
void punto_a(arbol ,int ,int* );

int maximo(arbol ,int );
void punto_b(arbol ,int* ,int[] );

int cuenta_hijos(arbol );
int existe(arbol ,int );
int punto_c (arbol ,int );

int main(){

    arbol a = NULL;
    int K =1, cont = 0, N = 0, Q = 1, mayores[MAX];

    // ÁRBOL 1 
    addnodo(&a, 5);
    addnodo(&(a->izq), 10);
    addnodo(&(a->izq->der), 3);
    addnodo(&(a->izq->izq), 1);

    // ÁRBOL 2 
    addnodo(&(a->der), 8);
    addnodo(&(a->der->izq), 2);

    // ÁRBOL 3 
    addnodo(&(a->der->der), 15);
    addnodo(&(a->der->der->izq), 4);
    addnodo(&(a->der->der->izq->der), 6);
    addnodo(&(a->der->der->izq->der->der), 7);
    addnodo(&(a->der->der->izq->izq), 9);
    addnodo(&(a->der->der->izq->izq->izq), 12);

    punto_a(a,K,&cont);
    printf("hay %d arboles de almenos %d de altura\n", cont,K);

    punto_b(a,&N,mayores);
    printf("Maximos de cada arbol:\n");
    for(int i = 0; i < N ; i++)
        printf("[%d] ",mayores[i]);
    printf("\n");

    if (punto_c(a,Q))
        printf("Todos los arboles contienen al menos un nodo de grado %d\n",Q);
    else
        printf("No todos los arboles contienen al menos un nodo de grado %d\n",Q);

    

    return 0;
}

int altura(arbol a){
    if (a == NULL)
        return 0;
    else
        if (altura(a->izq) > altura(a->der))
            return 1 + altura(a->izq);
        else
            return 1 + altura(a->der);
}

void punto_a(arbol a, int K, int* cont){

    while (a != NULL){
        if (altura(a->izq) >= K)
            (*cont)++;
        a = a->der;
    }

}

int maximo(arbol a, int max){
    if (a == NULL)
        return max;
    else{
    if (a->dato > max)
        max = a->dato;

    max = maximo(a->izq, max);
    max = maximo(a->der, max);

    return max;
    }
        
}

    
void punto_b(arbol a, int* N, int mayores[MAX]){

    while (a != NULL){
        mayores[*N] = maximo(a->izq, a->dato);
        (*N)++;
        a = a->der;
    }

}

int cuenta_hijos(arbol a){
    int cont = 0;
    while (a != NULL){
        cont++;
        a = a->der;
    }

    return cont;

}

int existe(arbol a, int Q) {

    if (a == NULL)
        return 0; 
    else
        if (cuenta_hijos(a->izq) == Q)
            return 1;
        else
            return existe(a->izq, Q) || existe(a->der, Q);
}

int punto_c (arbol a, int Q){

    while (a != NULL && (cuenta_hijos(a->izq) == Q || existe(a->izq, Q)))
        a = a->der;

    if (a == NULL)
        return 1;
    else 
        return 0;


}