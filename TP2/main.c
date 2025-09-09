#include <stdio.h>
#include <string.h>
#include "scanner.h"

extern char lexema[256];

static void imprimir(int tk, const char *lx) {
    switch (tk) {
        case 2:  printf("Identificador '%s'\n", lx); break;
        case 4:  printf("Constante '%s'\n", lx); break;
        case 5:  printf("Paréntesis que abre '('\n"); break;
        case 6:  printf("Paréntesis que cierra ')'\n"); break;
        case 7:  printf("Coma ','\n"); break;
        case 8:  printf("Punto '.'\n"); break;
        case 9:  printf("Menos '-'\n"); break;
        case 10: printf("Más '+'\n"); break;
        case 11: printf("Multiplicación '*'\n"); break;
        case 12: printf("Barra '/'\n"); break;
        case 13: printf("Por ciento '%'\n"); break;
        case 15: printf("Asignación '<-'\n"); break;
        case 17: printf("Error en asignación solo vino '<'\n"); break;
        case 18: printf("Error de constante \"%s\"\n", lx); break;
        default: break;
    }
}

int main(void) {
    for (;;) {
        int tk = scanner(stdin);

        if (tk == 16) {
            // 16 puede ser FDT o Error general según tu implementación
            if (lexema[0] == '\0') {
                // Fin de texto verdadero
                break;
            } else {
                // Error general (símbolo no válido)
                printf("Error general \"%s\"\n", lexema);
                continue;
            }
        }

        imprimir(tk, lexema);
    }
    return 0;
}
