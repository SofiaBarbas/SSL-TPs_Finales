#include <stdio.h>
#include <string.h>
#include "scanner.h"

int main(void) {
    for (;;) {
        int token = scanner(stdin);

        if (token == 16) { // FDT
            break;
        }

        imprimir(token, lexema);
    }
    return 0;
}

