/*Dada una lista simplemente enlazada de caracteres, escribir una función void que:
a) muestre su contenido.
b) devuelva la cantidad de nodos que poseen vocales.
c) indique si la lista está ordenada.
d) elimine el elemento ubicado en una posición P (entero) pasada como parámetro.*/

#include <stdlib.h>
#include <stdio.h>
//#define MAX 30

typedef struct nodo{
    char dato;
    struct nodo *sig;
}nodo;

typedef nodo * TLista;

void carga_lista(TLista * , char [], int );
void muestra_lista(TLista );
int cuenta_vocales(TLista );
int esta_ordenada(TLista );
void elimina_de_lista(TLista *, int );

int main (){
    TLista L = NULL;
    char vec[]={'z','y','r','q','i','e','a'};
    int N = 7, vocales;
    

    carga_lista(&L,vec,N);
    vocales = cuenta_vocales(L);
    //inciso a)
    muestra_lista(L);
    printf("\n");
    //inciso b)
    if (vocales)
        printf("la cantidad de vocales es de: %d\n", vocales);
    else
        printf("no hay vocales en esta lista\n");
    printf("\n");

    if (esta_ordenada(L))
        printf("los elementos se encuentran ordenados\n");
    else
        printf("los elementos se encuentran desordenados\n");
    printf("\n");
    
    elimina_de_lista(&L,0);
    muestra_lista(L);

    return 0;
}

//esta carga invierte el contenido de forma que la lista sera: i,z,o...
void carga_lista(TLista * L, char vec[], int N){
    int i = 0;
    TLista aux = NULL;

    for (i; i < N; i++){
        aux = (TLista) malloc(sizeof(nodo));
        aux->dato = vec[i];
        aux->sig = *L;
        *L = aux; 

    }
}
//inciso a)
void muestra_lista(TLista L){
    TLista aux = NULL;
    aux = L;

    while(aux != NULL){
        if(aux->sig == NULL)
            printf("[%c]",aux->dato);
        else
            printf("[%c]->",aux->dato);

        aux = aux->sig; 

    }

}
//inciso b)
int cuenta_vocales(TLista L){
    int cont = 0;
    TLista aux = NULL;
    aux = L;

    while (aux != NULL){
        if (aux->dato == 'a' || aux->dato == 'e' || aux->dato == 'i' || aux->dato == 'o' || aux->dato == 'u')
            cont++;
        aux = aux->sig;
    }
    return cont;
}
//inciso c)
int esta_ordenada(TLista L){
    TLista aux = L;

    while (aux != NULL && aux->sig != NULL && aux->dato <= aux->sig->dato)
        aux = aux->sig;

    return aux->sig == NULL;
}
//inciso c)
void elimina_de_lista(TLista * L, int P){
    TLista ant, act;
    int i = 0;

    if (*L != NULL){
        if (P == 0){
            act = *L;
            *L = (*L)->sig;
            free(act);
        }
        else{
            act = *L;
            while (act != NULL && P != i){
                ant = act;
                act = act->sig;
                i++;
            }

            if (act != NULL){
                ant->sig = act->sig;
                free(act);
            }
        }
    }

}