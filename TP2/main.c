#include <stdio.h>
#include <string.h>
#include "scanner.h"

int main(void) {
    for (;;) {
        int token = scanner(stdin);

        if (token == TOKEN_FDT) { // FDT
            break;
        }

        imprimir(token, lexema);
    }
    return 0;
}

void imprimir(int token, const char *lexema) {
    switch (token) {
        case TOKEN_IDENTIFICADOR:  printf("Identificador '%s'\n", lexema); break;
        case TOKEN_CONSTANTE:  printf("Constante '%s'\n", lexema); break;
        case TOKEN_PARENTESIS_ABRE:  printf("Paréntesis que abre '('\n"); break;
        case TOKEN_PARENTESIS_CIERRA:  printf("Paréntesis que cierra ')'\n"); break;
        case TOKEN_COMA:  printf("Coma ','\n"); break;
        case TOKEN_PUNTO:  printf("Punto '.'\n"); break;
        case TOKEN_MENOS:  printf("Menos '-'\n"); break;
        case TOKEN_MAS: printf("Más '+'\n"); break;
        case TOKEN_ASTERISCO: printf("Multiplicación '*'\n"); break;
        case TOKEN_BARRA: printf("Barra '/'\n"); break;
        case TOKEN_PORCIENTO: printf("Por ciento '%%'\n"); break;
        case TOKEN_ASIGNACION: printf("Asignación '<-'\n"); break;

        case TOKEN_ERROR_GENERAL: printf("Error general \'%s\'\n", lexema); break;          // ERROR_COMUN
        case TOKEN_ERROR_ASIGNACION: printf("Error en asignación solo vino '<'\n"); break;     // ERROR_ASIGNACION
        case TOKEN_ERROR_CONSTANTE: printf("Error de constante \'%s\'\n", lexema); break;     // ERROR_CONSTANTE

        default: break;
    }
}


