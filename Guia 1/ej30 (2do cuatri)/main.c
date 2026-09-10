/*Desarrollar un programa que lea y procese un archivo de texto generado por un radar vigía.
Cada línea contiene 
patente de un vehículo (ANU7: alfanumérico de 7 caracteres), 
velocidad registrada (entero positivo), 
velocidad máxima permitida (entero positivo), 
fecha y hora de la medición (ANU16, formato aaaa/mm/dd hh:nn). 
Cada dato está separado por un espacio. 
El programa debe generar un archivo binario con los registros donde la velocidad registrada supere en más de un 20% a la velocidad máxima. 
Cada registro del archivo binario contiene los mismos datos que el archivo de texto. 
Mostrar, al final del proceso, la cantidad de mediciones procesadas y la cantidad de registros generados en el archivo binario.*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char patente [8];
    unsigned int velocidad, velocidad_max;
    char fecha_y_hora[17];
}velmax;

void procesa_archivos(int * , int * );


int main(){
    int mediciones = 0, generados = 0;
    procesa_archivos(&mediciones, &generados);
    printf("Se procesaron %d mediciones y se generaron %d registros nuevos", mediciones, generados);
    return 0;
}

void procesa_archivos(int * mediciones, int * generados){

    FILE * arch_lectura, * arch_escritura;
    char patente [8];
    unsigned int velocidad, velocidad_max;
    char fecha_y_hora[17];
    
    velmax nuevo;

    arch_lectura = fopen ("radar.txt","r");
    if (arch_lectura == NULL)
        printf("No se pudo abrir el archivo para leer\n");
    else {
        arch_escritura = fopen("velocidades_max.dat","wb");
            if (arch_escritura == NULL)
                printf("No se pudo abrir el archivo para leer\n");
            else {
                while(fscanf(arch_lectura,"%7s %d %d %16[^\n]",patente, &velocidad, &velocidad_max, fecha_y_hora) == 4){
                if (velocidad > velocidad_max * 1.2) {
                    strcpy(nuevo.patente,patente);
                    nuevo.velocidad = velocidad;
                    nuevo.velocidad_max = velocidad_max;
                    strcpy(nuevo.fecha_y_hora, fecha_y_hora);

                    fwrite(&nuevo,sizeof(velmax),1,arch_escritura);
                    (*generados)++;             
                }
                (*mediciones)++;
            }
        }
    }
    fclose(arch_lectura);
    fclose(arch_escritura);
}