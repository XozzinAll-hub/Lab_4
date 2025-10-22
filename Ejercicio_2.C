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
    const char *punt = ".,;:!?\"'()[]{}<>-";
    const char *p = punt;
    while (*p) {
        if (c == *p) {
            return 1;
        }
        p++;
    }
    return 0;
}
//funcion para inicializar el lector de buffer
void iniciar_LectorBuffer(LectorBuffer *lector, FILE *file) {
    lector->file = file;
    lector->pos = 0;
    lector->size = fread(lector->buffer, 1, BUFFER_SIZE, file);
}
int siguienteCaracter(LectorBuffer *lector) {
    if (lector->pos >= lector->size) {
        //recargar el buffer
        lector->size = fread(lector->buffer, 1, BUFFER_SIZE, lector->file);
        lector->pos = 0;
        if (lector->size == 0) {
            return EOF; //fin de archivo
        }
    }
    return lector->buffer[lector->pos++];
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
    int reemplazos = 0;
    int enPalabra = 0; //bandera para indicar si estamos dentro de una palabra
    int c;
    //diseniar un buffer para la palabra actual
    char *palabra = NULL;
    int tamPalabra = 0;
    int capacidadPalabra = 0;

    while ((c = siguienteCaracter(&lector)) != EOF) //CREAR FUNCION siguienteCaracter para leer el siguiente caracter del buffer
    {
        if (isspace((unsigned char)c) || Puntuacion((char)c))
        {
            if (enPalabra) {
                palabra[tamPalabra] = '\0'; //terminar la cadena
                //comparar la palabra con la palabra a buscar
                if (strcmp(palabra, argv[2]) == 0) {
                    fprintf(salida, "%s", argv[3]); //escribir la palabra de reemplazo en el archivo de salida
                    reemplazos++;
                } else {
                    //escribir la palabra original en el archivo de salida
                    fprintf(salida, "%s", palabra);
                }
                free(palabra);//liberar memoria del buffer de la palabra y reiniciar variables
                palabra = NULL;
                tamPalabra = 0;
                capacidadPalabra = 0;
                enPalabra = 0;
            }
            //escribir el caracter actual (espacio o puntuacion) en el archivo de salida
            fputc(c, salida);
        } else {
            //agregar el caracter al buffer de la palabra
            if (tamPalabra + 1 >= capacidadPalabra) {
                capacidadPalabra = capacidadPalabra == 0 ? 32: capacidadPalabra * 2; //reservar memoria
                char *temp = (char *)realloc(palabra, capacidadPalabra);
                if (!temp) {
                    printf("Error de memoria\n");
                    free(palabra);
                    fclose(entrada);
                    fclose(salida);
                    return 1;
                }
                palabra = temp;
            }
            palabra[tamPalabra++] = c;
            enPalabra = 1;
        }

    }
    //cerrar archivos
    if (enPalabra && palabra) {
        palabra[tamPalabra] = '\0';
        if (strcmp(palabra, argv[2]) == 0) {
            fprintf(salida, "%s", argv[3]);
            reemplazos++;
        } else {
            fprintf(salida, "%s", palabra);
        }
        free(palabra);
        palabra = NULL;
    }
    fclose(entrada);
    fclose(salida);
    printf("Reemplazos realizados: %d\n", reemplazos);
    return 0;
}