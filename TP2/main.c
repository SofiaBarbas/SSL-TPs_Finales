#include <stdio.h>
#include <string.h>
#include "scanner.h"

extern char lexema[256];
static void imprimir(int token, const char *lexema);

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

static void imprimir(int token, const char *lexema) {
    switch (token) {
        case 2:  printf("Identificador '%s'\n", lexema); break;
        case 4:  printf("Constante '%s'\n", lexema); break;
        case 5:  printf("Paréntesis que abre '('\n"); break;
        case 6:  printf("Paréntesis que cierra ')'\n"); break;
        case 7:  printf("Coma ','\n"); break;
        case 8:  printf("Punto '.'\n"); break;
        case 9:  printf("Menos '-'\n"); break;
        case 10: printf("Más '+'\n"); break;
        case 11: printf("Multiplicación '*'\n"); break;
        case 12: printf("Barra '/'\n"); break;
        case 13: printf("Por ciento '%%'\n"); break;
        case 15: printf("Asignación '<-'\n"); break;

        case 200: printf("Error general \"%s\"\n", lexema); break;          // ERROR_COMUN
        case 201: printf("Error en asignación solo vino '<'\n"); break; // ERROR_ASIGNACION
        case 202: printf("Error de constante \"%s\"\n", lexema); break;     // ERROR_CONSTANTE

        default: break;
    }
}
