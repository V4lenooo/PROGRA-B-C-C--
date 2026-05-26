/*Desarrollar funciones para:
a) calcular la profundidad de un árbol binario.
b) retornar la longitud de la cadena más larga de un árbol binario de cadenas.
c) devolver la cantidad de hijos derechos que contiene un árbol binario
        hola
      /      \
    buenas    adios
          \        \ 
           saludos  hasta luego
                               \
                                nos vemos
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arboles.h"

int punto_a (arbol );
void punto_b (arbol ,int * );
int punto_c (arbol );

int main(){
    arbol a = NULL;
    int max_cadena = 0;
    
    addnodo(&a,"hola");
    addnodo(&a->izq,"buenas");
    addnodo(&a->izq->der,"saludos");
    addnodo(&a->der,"adios");
    addnodo(&a->der->der,"hasta luego");
    addnodo(&a->der->der->der,"nos vemos");


    printf("la profundidad del arbol es de: %d\n", punto_a(a));

    punto_b(a, &max_cadena);
    printf("la cadena mas larga mide: %d\n", max_cadena);

    printf("el arbol tiene %d hijos a derecha\n", punto_c(a));

    return 0;
}

int punto_a (arbol a){
    int prof_der, prof_izq;
    
    if (a == NULL)
        return 0;
    else {
        prof_der = 1 + punto_a(a->der);
        prof_izq = 1 + punto_a(a->izq);

        if (prof_der > prof_izq)
            return prof_der;
        else
            return prof_izq;
    }
}

void punto_b (arbol a, int * max_cadena){
    int largo;
    if (a != NULL){
           
        punto_b(a->der,max_cadena);
        punto_b(a->izq,max_cadena);

        largo = strlen(a->dato);

        if (largo > *max_cadena)
            *max_cadena = largo;
    }
}

int punto_c(arbol a){
    if (a == NULL)
        return 0;
    else{
        if (a->der != NULL)
            return 1+punto_c(a->der)+punto_c(a->izq);
        else
            return punto_c(a->izq);
    }

}