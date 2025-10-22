#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 4096

//funcion para remplazar palabras de un archivo
// leer el archivo y modificar el contenido
// se ocupa crear un buffer para leer el archivo por partes

typedef struct {//struct para manejar el buffer de lectura
    FILE *file;
    char buffer[BUFFER_SIZE];
    int pos;
    int size;
} LectorBuffer;

int Puntuacion(char c) {//funcion para detectar signos de puntuacion
    char *punt = ".,;:!?\"'()[]{}<>-";
    char *p = punt;
    while (*p) {
        if (c == *p ) {
            return 1;
            p++;
        }
        return 0;
    }

}
//funcion para inicializar el lector de buffer
void iniciar_LectorBuffer(LectorBuffer *lector, FILE *file) {
    lector->file = file;
    lector->pos = 0;
    lector->size = fread(lector->buffer, 1, BUFFER_SIZE, file);
}


int main(int argc, char *argv[]) {
    if (argc != 4) { //error en argumentos no aportados por el usuario al iniciar el programa
        printf("Uso: %s <archivo> <buscar> <reemplazar>\n", argv[0]);
        return 1;
    }
    //abrir archivo de entrada dado por el ususario 
    FILE *entrada = fopen(argv[1], "r");
    if (!entrada) {//si falla al abrir, mostrar error y salir
        printf("Error abriendo '%s'\n", argv[1]);
        return 1;
    }
    char nombre_salida[256]; //el numero esta basado en el maximo de caracteres para un nombre de archivo
    snprintf(nombre_salida, sizeof(nombre_salida), "modificado_%s", argv[1]);
    FILE *salida = fopen(nombre_salida, "w");
    if (!salida) { //si falla al crear el archivo de salida, mostrar error y salir 
        printf("Error creando '%s'\n", nombre_salida);
        fclose(entrada);
        return 1;
    }
    LectorBuffer lector;
    iniciar_LectorBuffer(&lector, entrada);
}