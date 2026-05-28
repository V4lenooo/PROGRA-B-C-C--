#define MAX 30
typedef char TElementoA[MAX];

typedef struct nodo{
        TElementoA dato;
        struct nodo *izq;
        struct nodo *der;
} NODO;
typedef NODO * arbol;

void addnodo(arbol * a, char e[] );