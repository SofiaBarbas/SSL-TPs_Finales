#include <stdio.h>
#include <stdlib.h>
#include "scanner.h" //Antes estaba el scanner.c

void imprimirToken(int token);

int main(int argc, char *argv[]) {
    int token;
    
    do {
        token = scanner(stdin);
        imprimirToken(token);
    } while (token != FDT_ESTADO);
    
    return 0;
}

void imprimirToken(int token) {
    switch (token) {
        case IDENTIFICADOR_ESTADO:
            printf("Identificador: %s\n", lexema);
            break;
        case CONSTANTE_ESTADO:
            printf("Constante: %s\n", lexema);
            break;
        case PARENTESIS_ABRE_ESTADO:
            printf("Parentesis Abre: %s\n", lexema);
            break;
        case PARENTESIS_CIERRA_ESTADO:
            printf("Parentesis Cierra: %s\n", lexema);
            break;
        case COMA_ESTADO:
            printf("Coma: %s\n", lexema);
            break;
        case PUNTO_ESTADO:
            printf("Punto: %s\n", lexema);
            break;
        case MENOS_ESTADO:
            printf("Menos: %s\n", lexema);
            break;
        case MAS_ESTADO:
            printf("Mas: %s\n", lexema);
            break;
        case ASTERISCO_ESTADO:
            printf("Asterisco: %s\n", lexema);
            break;
        case BARRA_ESTADO:
            printf("Barra: %s\n", lexema);
            break;
        case PORCIENTO_ESTADO:
            printf("Porciento: %s\n", lexema);
            break;
        case ASIGNACION_ESTADO:
            printf("Asignacion: %s\n", lexema);
            break;
        case FDT_ESTADO:
            printf("Fin de archivo\n");
            break;
        case ERROR_ASIGNACION_ESTADO:
            printf("Error de asignacion: %s\n", lexema);
            break;
        case ERROR_CONSTANTE_ESTADO:
            printf("Error de constante: %s\n", lexema);
            break;
        default:
            printf("Error general: %s\n", lexema);
            break;
    }
}
