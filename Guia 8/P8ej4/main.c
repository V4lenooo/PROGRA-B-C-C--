/*Desarrollar un subprograma que reciba como parámetro una matriz de adyacencia que
representa un digrafo sin aristas ponderadas y retorne en la misma matriz el grafo subyacente.*/

#include <stdio.h>

#define MAX 4

void mostrar_matriz(int [][MAX], int );
void subyacente(int ,int [][MAX]);

int main(){
    int mat[MAX][MAX] = {{0,1,0,1},{0,0,1,0},{1,1,0,0},{0,0,1,0}};


    subyacente(MAX, mat);
    mostrar_matriz(mat, MAX);

    return 0;
}

void mostrar_matriz(int mat[][MAX], int N){
    int i, j;

    for(i = 0; i < N; i++){
        printf("[");
        for(j = 0; j < N; j++){
            printf("%d ", mat[i][j]);
        }
        printf("]");
        printf("\n");
    }
}

void subyacente (int N, int mat[][MAX]){
    int mat_aux[MAX][MAX] = {0};
    int i, j;

  

    for(i = 0; i < N; i++){
        for(j = 0; j < N; j++){
            if (mat[i][j] == 1 || mat[j][i] == 1)
                mat_aux[i][j] = 1;
        }
    }

    for(i = 0; i < N; i++){
        for(j = 0; j < N; j++){
            mat[i][j] = mat_aux[i][j];
        }
    }

}

