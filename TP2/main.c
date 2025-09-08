#include <stdio.h>
#include <stdlib.h>
#include "scanner.h" //Antes estaba el scanner.c

int main(int argc, char *argv[]) {

    int token;
    while ((token = scanner(stdin)) != FDT) {
    }
    return 0;

}
