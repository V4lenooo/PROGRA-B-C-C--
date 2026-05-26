oid muestra_equipos_X(TListaE equipos, int X){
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