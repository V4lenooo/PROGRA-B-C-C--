/*Implementar un programa de biblioteca que administre la siguiente estructura: un arreglo de listas simples 
ordenadas alfabéticamente con los autores que comiencen con la misma letra, 
osea que habrá un elemento del arreglo por cada letra del abecedario, aunque no existan autores que comiencen con dicha letra. 
Para cada autor existe una sublista, ordenada por título, con los libros disponibles para ser prestados de cada autor:
    • Autor
    • Sublista de libros de dicho autor
    o Titulo
    o Autor
    o Año de edición
Se debe poder agregar libros a esta estructura.
Además, gestionar una lista de socios con una sublista de libros prestados. Permitir las
operaciones de registrar préstamos (mover el nodo de la sublista del autor al final de la sublista
de libros prestados para el socio) y devoluciones (mover nodo del libro prestado de dicha
sublista a la sublista del autor de acuerdo al orden indicado). Dicha lista posee la siguiente
estructura:
    • Socio
    • Sublista de libros prestados
    o Titulo
    o Autor
    o Año de edición
*/

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct nodito{
    char titulo[50], autor[50];
    int edicion;
    struct nodito *sig;}nodito;
typedef nodito * SubLista;

typedef struct nodo{
    char nombre[50];
    struct nodo *sig;
    SubLista sub;}nodo;
typedef nodo * TLista;

void inicia_vector(TLista [26]);
void agrega_libro(TLista [26]);
int busca_autor(TLista [26], int );

int main(){
    TLista abecedario[26];

    inicia_vector(abecedario);

    return 0;
}

void inicia_vector (TLista abecedario[26]){
    int i = 0;

    for (i; i < 26; i++)
        abecedario[i] = NULL;
    
}

void agrega_libro(TLista abecedario[26]){
    SubLista nuevo_libro;
    int i = 0, busca;
    char inicial;


    nuevo_libro = (SubLista) malloc(sizeof(nodito));
    printf("ingrese nombre de libro:\n");
    scanf("%s",nuevo_libro->titulo);
    printf("ingrese nombre del autor:\n");
    scanf("%s",nuevo_libro->autor);
    printf("ingrese el anio de la edicion:\n");
    scanf("%d",&nuevo_libro->edicion);

    inicial = toupper(nuevo_libro->autor[0]);
    busca = inicial - 'A';

}
    /*
    EJEMPLO (COMENTADO) DE ENLACE AL VECTOR Y A LA SUBLISTA:

    1) Con "busca" (0..25) elegis la lista principal de autores:
       TLista *listaAutores = &abecedario[busca];

    2) Buscas el autor en esa lista. Si no existe, creas un nodo autor e
       insertas ordenado por nombre:
       TLista antA = NULL, actA = *listaAutores;
       while (actA != NULL && strcmp(actA->nombre, nuevo_libro->autor) < 0) {
           antA = actA;
           actA = actA->sig;
       }
       if (actA == NULL || strcmp(actA->nombre, nuevo_libro->autor) != 0) {
           TLista nuevoAutor = (TLista) malloc(sizeof(nodo));
           strcpy(nuevoAutor->nombre, nuevo_libro->autor);
           nuevoAutor->sub = NULL;
           nuevoAutor->sig = actA;
           if (antA == NULL) *listaAutores = nuevoAutor;
           else antA->sig = nuevoAutor;
           actA = nuevoAutor;
       }

    3) Insertas el libro en la sublista de ese autor, ordenado por titulo:
       SubLista antL = NULL, actL = actA->sub;
       while (actL != NULL && strcmp(actL->titulo, nuevo_libro->titulo) < 0) {
           antL = actL;
           actL = actL->sig;
       }
       nuevo_libro->sig = actL;
       if (antL == NULL) actA->sub = nuevo_libro;
       else antL->sig = nuevo_libro;

    Nota: para usar este ejemplo, agrega #include <string.h> y corrige el
    ingreso del titulo: scanf("%49s", nuevo_libro->titulo);
    */