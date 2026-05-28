#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arboles.h"

void addnodo(arbol* a, TElementoA e) {
    *a = (arbol)malloc(sizeof(NODO));
    (*a)->dato = e;
    (*a)->izq = NULL;
    (*a)->der = NULL;
}