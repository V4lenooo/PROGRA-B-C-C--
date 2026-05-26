/*Se tiene una lista con equipos de fútbol (nombre y puntaje en el torneo), la cual está ordenada
descendentemente por puntaje (los equipos con el mismo puntaje están ordenados
alfabéticamente). Cada equipo cuenta con una sublista de jugadores (nombre y edad, estado
([A]ctivo, [S]uspendido)).
a) Listar para todos los clubes los jugadores cuyo nombre comienza con la letra K (dato). Al
finalizar mostrar cantidad de jugadores listados y el club que tiene más jugadores que
cumplan el criterio solicitado.
b) Listar los clubes que tienen un mínimo de X (dato) puntos junto con todos sus jugadores,
mostrando edad promedio de cada equipo.
c) Verificar si el equipo E (dato) tiene P (dato) puntos.
d) Eliminar los jugadores que se encuentren en estado inactivo en todos los equipos.*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX 30

typedef struct nodito{
    char nombre[MAX],estado;
    int edad;
    struct nodito *sig;
}nodito;
typedef nodito *SubLista; //jugadores

typedef struct nodo{
    char nombre[MAX];
    int puntaje;
    SubLista jugadores;
    struct nodo *sig;
}nodo;
typedef nodo * TListaE; //equipos

void carga_lista(TListaE * );
void lista_jugadores(TListaE , char );
void muestra_equipos_X (TListaE , int );
void verifica_equipo_E (TListaE , char [MAX], int );
void elimina_suspendidos(TListaE *);
void muestra_equipos(TListaE );

int main(){
    TListaE equipos = NULL;
    char K = 'R';
    char E[MAX] = "Aldosivi";
    int X = 20, P = 7;

    carga_lista(&equipos);
    //lista_jugadores(equipos,K);
    //muestra_equipos_X(equipos,X);
    //verifica_equipo_E(equipos,E,P);
    elimina_suspendidos(&equipos);
    muestra_equipos(equipos);
    return 0;
}

void muestra_equipos(TListaE equipos){
    SubLista auxJ;

    while(equipos != NULL){
        auxJ = equipos->jugadores;
        printf("%s:\n",equipos->nombre);

        while(auxJ != NULL){
            printf("%s\n", auxJ->nombre);
            auxJ = auxJ->sig;
        }
        printf("\n");
        equipos = equipos->sig;    
    }
    
}


void elimina_suspendidos(TListaE * equipos){
    SubLista auxJ, ant, act;
    TListaE aux_tlista;

    aux_tlista = *equipos;

    while (aux_tlista != NULL){
        act = aux_tlista->jugadores;
        ant = NULL;

        while (act != NULL){
            if (act->estado == 'S'){
                auxJ = act;
                if (act == aux_tlista->jugadores){
                    aux_tlista->jugadores = act->sig;
                    act = aux_tlista->jugadores;
                } else {
                    ant->sig = act->sig;
                    act = ant->sig;
                }
                free(auxJ);
            } else {
                ant = act;
                act = act->sig;
            }
        }
        aux_tlista = aux_tlista->sig;
    }
}




void verifica_equipo_E(TListaE equipos, char nombre[MAX], int P){

    while(equipos != NULL && strcmp(equipos->nombre, nombre) != 0){
        equipos = equipos->sig;
    }
    if (equipos == NULL)
        printf("no se encontro el equipo");
    else{
        if (equipos->puntaje == P)
            printf("%s tiene %d puntos",equipos->nombre,P);
        else
            printf("%s no tiene %d puntos (%d)",equipos->nombre,P,equipos->puntaje);
    }

}

void muestra_equipos_X(TListaE equipos, int X){
    int cont, sum_edad;
    SubLista auxJ;

    while(equipos != NULL){
        if(equipos->puntaje >= X){
            cont = 0; 
            sum_edad = 0;
            auxJ = equipos->jugadores;
            printf("%s:\n",equipos->nombre);

            while(auxJ != NULL){
                printf("%s\n", auxJ->nombre);
                cont++;
                sum_edad += auxJ->edad;
                auxJ = auxJ->sig;
            }
            printf("edad promedio: %5.2f\n",(float)sum_edad/cont);
        }
    equipos = equipos->sig;
    }
}

void lista_jugadores(TListaE equipos, char K){
    int cont=0, cont_tot=0, max_club = -999;
    char equipo_max[MAX];
    SubLista auxJ;
    
    while (equipos != NULL){
        cont = 0;
        auxJ = equipos->jugadores;
        while(auxJ != NULL){
            if (toupper(auxJ->nombre[0]) == K){
                cont++;
                printf("%s\n", auxJ->nombre);
            }
            auxJ = auxJ->sig;
        }
        if(cont > max_club){
            strcpy(equipo_max, equipos->nombre);
            max_club = cont; 
        }
        cont_tot += cont;
        equipos = equipos->sig;

    }
    printf("Cantidad de jugadores listados: %d\n", cont_tot);
    printf("El club que mas cumple el criterio es: %s\n", equipo_max);
}

void carga_lista(TListaE * L ){

    FILE * arch;
    arch = fopen ("datos.txt","r");
    if(arch == NULL)
        printf("archivo no encontrado");

    TListaE act, ant, aux;
    SubLista auxJ;
    char nombre_equipo[MAX], nombre_jugador[MAX], estado;
    int puntaje_equipo, edad;

    while(fscanf(arch,"%s %d", nombre_equipo, &puntaje_equipo) == 2){
        aux = (TListaE) malloc(sizeof(nodo));
        strcpy(aux->nombre, nombre_equipo);
        aux->puntaje = puntaje_equipo;
        aux->jugadores = NULL;

        act = *L;
        ant = NULL;

        if (act == NULL || (act->puntaje > aux->puntaje) || (act->puntaje == aux->puntaje && strcmp(act->nombre, aux->nombre) > 0)){
            aux->sig = *L;
            *L = aux;
        }
        else{
            while(act != NULL && (act->puntaje < aux->puntaje || (act->puntaje == aux->puntaje && strcmp(act->nombre, aux->nombre) < 0))){
                ant = act;
                act = act->sig;
            }
            ant->sig = aux;
            aux->sig = act;
        }
        while(fscanf(arch,"%s %d %c", nombre_jugador, &edad, &estado)==3){
            auxJ = (SubLista) malloc(sizeof(nodito));
            strcpy(auxJ->nombre, nombre_jugador);
            auxJ->edad = edad;
            auxJ->estado = estado;
            auxJ->sig = aux->jugadores;
            aux->jugadores = auxJ;

        }
    }
}