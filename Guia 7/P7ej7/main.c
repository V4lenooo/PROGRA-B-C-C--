#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arboles.h"
/**/
int sumanivel(arbol , int ,int );
int sumanivel_ia(arbol , int , int );

int main(){
    
    arbol a = NULL;
    int X = 3;

    addnodo(&a,1);
    addnodo(&a->izq,2);
    addnodo(&a->der,3);
    addnodo(&a->izq->izq,4);
    addnodo(&a->izq->der,5);
    addnodo(&a->der->izq,6);
    addnodo(&a->der->der,7);
    
    printf("La suma total del nivel %d es: %d", X, sumanivel(a,X,1));

    return 0;
}

int sumanivel(arbol a, int X, int nivel){ //funcion hecha por mi

    if (a == NULL || nivel > X)
        return 0;
    else
        if (nivel == X)
            return a->dato + sumanivel(a->der,X,nivel+1) + sumanivel(a->izq,X,nivel+1);
        else
            return sumanivel(a->der,X,nivel+1) + sumanivel(a->izq,X,nivel+1); 
         
}

int sumanivel_ia(arbol a, int X, int nivel){ // funcion simplificada por copilot
    if (a == NULL || nivel > X) {
        return 0;
    }
    if (nivel == X) {
        return a->dato;
    }
    return sumanivel(a->izq, X, nivel+1) + sumanivel(a->der, X, nivel+1);
}