#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arboles.h"
/**/
void semifinal(arbol , int ); // asumo que las semifinales siempre se van a encontrar en el 3er nivel de los arboles... 
void integrantes(arbol );

int main(){
    
    arbol a = NULL;
  
    addnodo(&a,"Francisco Cerundolo");
    addnodo(&a->izq,"Aryna Sabalenka");
    addnodo(&a->der,"Francisco Cerundolo");
    addnodo(&a->izq->izq,"Aryna Sabalenka");
    addnodo(&a->izq->der,"Casper Ruud");
    addnodo(&a->der->izq,"Coco Gauff");
    addnodo(&a->der->der,"Francisco Cerundolo");
    addnodo(&a->izq->izq->izq,"Jannik Sinner");
    addnodo(&a->izq->izq->der,"Aryna Sabalenka");
    addnodo(&a->izq->der->izq,"Casper Ruud");
    addnodo(&a->izq->der->der, "Mirra Andreeva");
    addnodo(&a->der->izq->izq,"Alexander Sverev");
    addnodo(&a->der->izq->der,"Coco Gauff");
    addnodo(&a->der->der->izq,"Francisco Cerundolo");
    addnodo(&a->der->der->der,"Solana Sierra");
    
    //a)
    printf("El ganador/a es: %s\n\n",a->dato);

    //b)
    printf("Los finalistas son: %s y %s\n\n", a->izq->dato, a->der->dato);

    //c)
    printf("Los semifinalistas son:\n");
    semifinal(a,1);

    //d)
    printf("Los integrantes son:\n");
    integrantes(a);
  
}
void semifinal (arbol a, int nivel){
    if (a != NULL){
        if (nivel == 2)
            printf("%s vs. %s\n\n", a->izq->dato, a->der->dato);
        semifinal(a->izq,nivel+1);
        semifinal(a->der,nivel+1);
    }
}
void integrantes(arbol a){
    if (a != NULL){
        if (a->izq == NULL && a->der == NULL)
            printf("-> %s\n", a->dato);
        integrantes(a->izq);
        integrantes(a->der);
    }
}