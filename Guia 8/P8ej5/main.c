/*Dado un vértice determinado de un digrafo representado en una matriz de adyacencia,
implementar funciones que devuelvan:
a) su grado de entrada
b) su grado de salida
c) el grado de dicho vértice*/

#include <stdio.h>

#define MAX 4

int punto_a(int [MAX][MAX], int );
int punto_b(int [MAX][MAX], int );
int punto_c(int [MAX][MAX], int );

int main(){
    int mat[MAX][MAX] = {{0,1,0,1},{0,0,1,0},{1,1,0,0},{0,0,1,0}};
    //int mat_sub[MAX][MAX] = {{0,1,1,1},{1,0,1,0},{1,1,0,1},{1,0,1,0}};
    int vertice = 3;

    printf("Vertice %d\nGr. entrada: %d\nGr. salida: %d\nGrado: %d\n", vertice, punto_a(mat, vertice), punto_b(mat, vertice), punto_c(mat, vertice));

    return 0;
}

int punto_a(int mat[MAX][MAX], int v){
    int i, cont = 0;

    for (i = 0; i < MAX; i++)
        if (mat[i][v] == 1)
            cont++;

    return cont;
}

int punto_b(int mat[MAX][MAX], int v){
    int j, cont = 0;

    for (j = 0; j < MAX; j++)
        if (mat[v][j] == 1)
            cont++;

    return cont;

}

int punto_c(int mat[MAX][MAX], int v){
    return punto_a(mat, v) + punto_b(mat, v);

}