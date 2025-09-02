#include "scanner.h"
#include <string.h>

int obtener_columna(char c) {
    if (isalpha(c)) return 0; // Columna 0 para letras 'L'
    if (isdigit(c)) return 1;
    if (c == '(') return 2;
    if (c == ')') return 3;
    if (c == '.') return 4;
    if (c == ',') return 5;
    if (c == '<') return 6;
    if (c == '-') return 7;
    if (c == '*') return 8;
    if (c == '+') return 9;
    if (c == '/') return 10;
    if (c == '%') return 11;
    if (c == '#') return 12;
    if (c == ' ') return 13; // Espacio 'esp'
    if (c == EOF) return 14; // Fin de archivo 'fdt'
    
    return 99; // Retorna un valor de error para caracteres no válidos.
}
