#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 30

typedef struct nodito{
    char nombre[MAX], activo;
    int edad;
    struct nodito *sig;
} nodito;
typedef nodito *Sublista;
typedef struct nodo{
    char nombre[MAX];
    int puntaje;
    Sublista LJ;
    struct nodo *sig;
} nodo;
typedef nodo *TListaE;

void cargarLista(TListaE *LE);
void mostrarLista(TListaE LE);
void listaNombresK(TListaE LE, char k);
void equiposMinX(TListaE LE, int x);
void equipoEtieneX(TListaE LE, char e[MAX], int p);
void eliminaInactivos(TListaE LE);

int main(){
    TListaE listaEquipos = NULL;
    char K, E[MAX];
    int X, P;
    cargarLista(&listaEquipos);
    /*mostrarLista(listaEquipos);
    printf("Ingrese una inicial: ");
    scanf("%c", &K);
    listaNombresK(listaEquipos, K);
    printf("Ingrese un punjate mínimo: ");
    scanf("%d", &X);
    equiposMinX(listaEquipos, X);
    printf("Ingrese un equipo: ");
    scanf("%s", E);
    printf("Ingrese un puntaje: ");
    scanf("%d", &P);
    equipoEtieneX(listaEquipos, E, P);*/
    eliminaInactivos(listaEquipos);
    mostrarLista(listaEquipos);
    return 0;
}

void cargarLista(TListaE *LE){
    FILE *arch;
    arch = fopen("datos.txt", "rt");
    TListaE aux, ant, act;
    Sublista auxS;
    char nomE[MAX], nomJ[MAX], actJ;
    int puntE, edadJ;
    while(fscanf(arch, "%s %d", nomE, &puntE) == 2){
        aux = (TListaE) malloc(sizeof(nodo));
        strcpy(aux->nombre, nomE);
        aux->puntaje = puntE;
        aux->LJ = NULL;
        act = *LE;
        ant = NULL;
        if(act == NULL || (act->puntaje > aux->puntaje) || (act->puntaje == aux->puntaje && strcmp(act->nombre, aux->nombre) > 0)){
            aux->sig = *LE;
            *LE = aux;
        }
        else{
            while(act != NULL && (act->puntaje < aux->puntaje || (strcmp(act->nombre, aux->nombre) < 0 && act->puntaje == aux->puntaje))){
                ant = act;
                act = act->sig;
            }
            ant->sig = aux;
            aux->sig = act;
        }
        while(fscanf(arch, "%s %d %c", nomJ, &edadJ, &actJ) == 3){
            auxS = (Sublista) malloc(sizeof(nodito));
            strcpy(auxS->nombre, nomJ);
            auxS->edad = edadJ;
            auxS->activo = actJ;
            auxS->sig = aux->LJ;
            aux->LJ = auxS;
        }
    }
}

void mostrarLista(TListaE LE){
    Sublista auxS;
    while(LE != NULL){
        printf("Equipo: %s - Puntaje: %d\n", LE->nombre, LE->puntaje);
        auxS = LE->LJ;
        printf("Jugadores: \n");
        while(auxS != NULL){
            printf("Nombre: %s - Edad: %d - Activo: %c\n", auxS->nombre, auxS->edad, auxS->activo);
            auxS = auxS->sig;
        }
        LE = LE->sig;
    }
}

void listaNombresK(TListaE LE, char k){
    Sublista auxS;
    int cantTotalK = 0, cantKE, maxECantK = -1;
    char maxECantKNom[MAX];
    strcpy(maxECantKNom, "");
    while(LE != NULL){
        cantKE = 0;
        auxS = LE->LJ;
        while(auxS != NULL){
            if(auxS->nombre[0] == k){
                printf("%s\n", auxS->nombre);
                cantKE++;
            }
            auxS = auxS->sig;
        }
        if(cantKE > maxECantK){
            maxECantK = cantKE;
            strcpy(maxECantKNom, LE->nombre);
        }
        cantTotalK += cantKE;
        LE = LE->sig;
    }
    printf("Cantidad de jugadores listados: %d\n", cantTotalK);
    printf("El club que mas cumple el criterio es: %s\n", maxECantKNom);
}

void equiposMinX(TListaE LE, int x){
    Sublista auxS;
    int sumEdadJ, conJ;
    while(LE != NULL && LE->puntaje < x)
        LE = LE->sig;
    if(LE == NULL)
        printf("No hay equipos con minimo esos puntos\n");
    else{
        while(LE != NULL){
            conJ = sumEdadJ = 0;
            auxS = LE->LJ;
            while(auxS != NULL){
                conJ++;
                sumEdadJ += auxS->edad;
                auxS = auxS->sig;
            }
            if(conJ == 0)
                printf("No hay jugadores\n");
            else
                printf("Promedio de edad de %s: %5.2f\n", LE->nombre, (float) sumEdadJ / conJ);
            LE = LE->sig;
        }
    }
}

void equipoEtieneX(TListaE LE, char e[MAX], int p){
    while(LE != NULL && strcmp(LE->nombre, e) != 0)
        LE = LE->sig;
    if(LE == NULL)
        printf("El equipo %s no está\n", e);
    else
        if(LE->puntaje == p)
            printf("Sí, %s tiene %d puntos\n", e, p);
        else
            printf("El equipo %s no tiene %d puntos\n", e, p);
}

void eliminaInactivos(TListaE LE){
    Sublista ant, act, elim;
    while(LE != NULL){
        ant = NULL;
        act = LE->LJ;
        while(act != NULL){
            if(act->activo == 'S'){
                elim = act;
                if(act == LE->LJ)
                    LE->LJ = act->sig;
                else
                    ant->sig = act->sig;
                free(elim);
            }
            else
                ant = act;
            act = act->sig;
        }
        LE = LE->sig;
    }
}
