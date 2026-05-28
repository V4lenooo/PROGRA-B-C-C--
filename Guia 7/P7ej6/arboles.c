#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arboles.h"

void addnodo(arbol* a, char e[]) {
    *a = (arbol)malloc(sizeof(NODO));
    strcpy((*a)->dato, e);
    (*a)->izq = NULL;
    (*a)->der = NULL;
}