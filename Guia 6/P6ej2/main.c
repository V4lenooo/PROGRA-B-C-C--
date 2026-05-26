/*Generar una lista simplemente enlazada a partir del contenido de un arreglo de N enteros no
ordenados:
a) invirtiendo el orden de sus elementos (no se permite recorrer el arreglo comenzando por el
último elemento)
b) manteniendo el orden de sus elementos.
c) de forma ordenada*/

#include <stdio.h>
#include <stdlib.h>
#define MAX 30

typedef struct nodo{
    int dato;
    struct nodo *sig;
}nodo;

typedef nodo * TLista;

void crea_vector(int [], int *);
void crea_lista_invertida(TLista * , int [], int );
void crea_lista_en_orden(TLista * , int [], int );
void crea_lista_ordenada(TLista *, int [], int );

void muestra_lista(TLista L);

int main(){
    int vec[MAX], N = 0;
    TLista L_inv = NULL, L_ord = NULL, L_ins_ord = NULL;

    printf("ingrese numeros, 0 para terminar\n");
    crea_vector(vec, &N);

    crea_lista_invertida(&L_inv,vec,N);
    muestra_lista(L_inv);

    crea_lista_en_orden(&L_ord,vec,N);
    muestra_lista(L_ord);

    crea_lista_ordenada(&L_ins_ord,vec,N);
    muestra_lista(L_ins_ord);

    return 0;
}

void crea_vector(int vec[MAX], int * N){
    int num;
    /*for (*N; *N < MAX && num != 0; (*N)++){
            printf("%d: ", *N + 1);
            scanf(" %d", &num);
            if (num != 0)
                vec[*N] = num;
    }*/
    printf("%d: ", *N + 1);
    scanf(" %d", &num);

    while((*N) < MAX && num != 0){
        vec[*N] = num;
        (*N)++;
        printf("%d: ", *N + 1);
        scanf(" %d", &num);
        
    }
   
}

void crea_lista_invertida(TLista * L, int vec[], int N){
    int i = 0;
    TLista aux = NULL;

    for (i; i < N; i++){
        aux = (TLista) malloc(sizeof(nodo));
        aux->dato = vec[i];
        aux->sig = *L;
        *L = aux; 

    }
}

void crea_lista_en_orden(TLista * L, int vec[], int N){
    int i = 0;
    TLista ant = NULL, act;

    for(i; i < N; i++){
        act = (TLista) malloc(sizeof(nodo));
        act->dato = vec[i];
        act->sig = NULL;

        if (*L == NULL){
            *L = act;
            ant = act;
        }
        else{
            ant->sig = act;
            ant = act;
        }

    }
}

void muestra_lista(TLista L){
    TLista aux = NULL;
    aux = L;

    while(aux != NULL){
        if(aux->sig == NULL)
            printf("[%d]",aux->dato);
        else
            printf("[%d]->",aux->dato);

        aux = aux->sig; 

    }
    printf("\n");

}

void crea_lista_ordenada(TLista * L, int vec[], int N){
    TLista aux, act, ant;
    int i=0;

    for(i; i < N; i++){
        aux = (TLista) malloc(sizeof(nodo));
        aux->dato = vec[i];

        if (*L == NULL || aux->dato < (*L)->dato){
            aux->sig = *L;
            *L = aux;
        }
        else{
            ant = NULL;
            act = *L;
            while(act != NULL &&  aux->dato > act->dato){
                ant = act;
                act = act->sig;
            }
            aux->sig = act;
            ant->sig = aux;
        }
    }
}