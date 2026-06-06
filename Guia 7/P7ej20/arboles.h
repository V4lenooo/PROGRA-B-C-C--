#define MAX 30
typedef int TElementoA;

typedef struct nodo{
        TElementoA dato;
        struct nodo *izq;
        struct nodo *der;
} NODO;
typedef NODO * arbol;

void addnodo(arbol * a, TElementoA e );