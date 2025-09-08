#include <stdio.h>
#include <stdlib.h>
#include "scanner.c"

int main(int argc, char *argv[]) {

    if (argc != 3 ) {
        printf("Esta escrito mal comando para ejecutar el main.c", argv[0]);
        return 1;
    }

    escanear();

    return 0;

}
