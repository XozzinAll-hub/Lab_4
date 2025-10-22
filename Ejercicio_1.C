#include <stdio.h>
#include <stdlib.h>
#include <time.h>
// funcion de matriz a arreglo y luego imprimir


//funcion para convertir matriz a arreglo [filas/columnas] -> [filas*columnas] 
void matrix_arreglo(int *matriz, int *arreglo, int filas, int columnas) {
    int *punteroM = matriz;
    for (int i = 0; i < filas*columnas; i++) {
        for (int j = 0; j < columnas; j++) {
            *(arreglo + i) = *punteroM;
            punteroM++;
        }
    }
}
void generador_aleatorio(int *matriz, int filas, int columnas, int maximo) {
    int *puntero = matriz;
    for (int i = 0; i < filas * columnas; i++)
    {
        *puntero = rand() % maximo + 1;
        puntero++;
    }
}

void prtintmatrix(int *matriz, int filas, int columnas) {
    printf("Matriz generada aleatoriamente:\n");
    int *punteroM = matriz;
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas; j++) {
            printf("%d ", *punteroM);
            punteroM++;
        }
        printf("\n");
    }
    printf("\n");
}

int main(){
    srand(time(NULL));
    printf("Ejercicio 1 inicializado....\n");
    int filas = 3;
    int columnas = 3;
    int elementos = filas * columnas;
    int matriz[filas][columnas];
    int arreglo[elementos];

    generador_aleatorio((int*)matriz, filas, columnas, 100);
    //mostrar la matriz generada
    prtintmatrix((int*)matriz, filas, columnas);
}
