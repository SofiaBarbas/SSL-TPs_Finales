#include <stdio.h>
#include <stdlib.h>
#include "tabla.h"

int main (int argc, char *argv[]) {

    if (argc < 3) {
        printf("Error: Faltan argumentos. Uso: programa inicio fin [incremento]\n");
        return 1;
    }

    float inicio = atof(argv[1]); //ATOF PARA OBTENERLOS POR EL COMANDO
    float fin = atof(argv[2]);
    float incremento = 1.0; //VALOR BASICO INCREMENTO

    if (argc >= 4) {
        incremento = atof(argv[3]);
    }

    armarTabla(inicio, fin, incremento);
    return 0;
}
