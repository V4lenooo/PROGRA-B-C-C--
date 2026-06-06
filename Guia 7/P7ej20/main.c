/*20. Dado un árbol binario proveniente de la conversión de un árbol general:
a) hallar la cantidad de nodos que habia en niveles impares.
b) obtener el promedio de las claves cuyo grado era K (dato de entrada).
c) obtener la altura del árbol original
d) determinar el grado del árbol original.*/
/*gcc main.c arboles.c -o main.exe if ($?) { .\main.exe }*/

#include <stdio.h>
#include <stdlib.h>
#include "arboles.h"

int punto_a(arbol , int );

int cuenta_hijos(arbol );
void cuenta_grados(arbol , int , int* , int* );
void punto_b (arbol ,int ,float* );

int punto_c(arbol );

void grado_max(arbol , int* );
void punto_d(arbol , int* );

int main (){
    arbol a = NULL;
    int nivel = 0;
    int K = 3; //grado
    int cont = 0;
    int max = 0;
    float prom = 0.0;

    //las fui definiendo asi pq qcyo (si lees esto hablame y te regalo una copia de don't starve together)

    addnodo(&a, 1);

    addnodo(&(a->izq), 2);
    addnodo(&(a->izq->der), 3);
    addnodo(&(a->izq->der->der), 4);
    addnodo(&(a->izq->izq), 5);
    addnodo(&(a->izq->izq->der), 6);
    addnodo(&(a->izq->der->der->izq), 7);

    printf("La cantidad de nodos en niveles impar es de: %d\n", punto_a(a,nivel));

    punto_b(a,K,&prom);
    printf("Promedio de claves con grado %d: %5.2f\n", K,prom);

    printf("La altura del arbol original es de: %d\n",punto_c(a));

    punto_d(a, &max);
    printf("El grado maximo del arbol es de: %d\n", max);

    return 0;
}

int punto_a(arbol a, int nivel){
    if (a == NULL)
        return 0;
    else
        if (nivel%2 != 0) 
            return 1 + punto_a(a->der,nivel) + punto_a(a->izq,nivel+1);
        else 
            return punto_a(a->der,nivel) + punto_a(a->izq,nivel+1);

}

int cuenta_hijos(arbol a){
    int cont = 0;
    while (a != NULL){
        cont++;
        a = a->der;
    }

    return cont;

}

void cuenta_grados(arbol a , int K, int* cont, int* suma){
    if(a != NULL){
        if (cuenta_hijos(a->izq) == K){
            *suma += a->dato;
            (*cont)++;
        }
        cuenta_grados(a->izq,K,cont,suma);
        cuenta_grados(a->der,K,cont,suma);
    }
}

void punto_b (arbol a, int K, float* prom){
    int cont = 0, suma = 0;

    cuenta_grados(a,K,&cont,&suma);

    if (cont)
        *prom = (float)suma/cont;
    else 
        *prom = 0.0;

}

int punto_c(arbol a){
    if (a == NULL)
        return 0;
    else 
        if (a->izq != NULL)
            return 1 + punto_c(a->izq) + punto_c(a->der);
        else
            return punto_c(a->izq) + punto_c(a->der);
}

void grado_max (arbol a, int* maximo){
    int hijos;
    if (a != NULL){
        hijos = cuenta_hijos(a->izq);
        if (hijos > *maximo)
            *maximo = hijos;
    }
}

void punto_d (arbol a, int* maximo){

    if (a != NULL){
        grado_max(a,maximo);
        punto_d(a->izq,maximo);
        punto_d(a->der,maximo);
    }
}