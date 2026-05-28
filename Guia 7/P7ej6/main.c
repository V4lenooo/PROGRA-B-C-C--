/*Dado un árbol binario de cadenas de caracteres retornar el nivel en el que se encuentra la
cadena más larga que comienza con A*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arboles.h"
void nivel_mas_larga(arbol , int , int * , int *);

/*     aura
      /    \
   dar      audiometria
      \                \ 
       ata              generalizacion
                                    \
                                     amablemente*/

int main(){
    int nivel_busq = 0, mas_larga = 0;;
    arbol a = NULL;
    
    addnodo(&a,"aura");
    addnodo(&a->izq,"dar");
    addnodo(&a->izq->der,"ata");
    addnodo(&a->der,"audiometrias");
    addnodo(&a->der->der,"generalizacion");
    addnodo(&a->der->der->der,"amablemente");

    nivel_mas_larga(a, 1, &mas_larga, &nivel_busq);
    printf("El nivel de la palabra mas larga que empieza con a es: %d\n", nivel_busq);



    return 0;
}

void nivel_mas_larga(arbol a, int nivel,int *mas_larga, int * nivel_busq){
    int largo;

    if (a != NULL){
        nivel_mas_larga(a->der, nivel + 1, mas_larga, nivel_busq);
        nivel_mas_larga(a->izq, nivel + 1, mas_larga, nivel_busq);

        largo = strlen(a->dato);
        if (a->dato[0] == 'a' && largo > *mas_larga){
            *mas_larga = largo;
            *nivel_busq = nivel;
        }
    }
}