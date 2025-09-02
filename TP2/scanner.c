#include "scanner.h"
#include <stdio.h>
#include <string.h>

int tablaTransicion[9][16] = {
//     L   D   (   )   .   <   -   *   +   /   %   #  esp fdt
    {  1,  3,  7,  7,  7,  7,  7,  7,  7,  7,  7,  5,  6,  0}, // estado 0
    {  1,  1,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2}, // estado 1
    { 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99}, // estado 2+ (final num)
    {  4,  3,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4,  4}, // estado 3 (abre paréntesis)
    { 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99}, // estado 4 (cierra paréntesis)
    { 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99}, // estado 5+ (num decimal)
    { 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99}, // estado 6+ (asignación)
    {  8,  8,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7}, // estado 7 (operadores)
    { 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99}, // estado 8 (error)
    { 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99, 99}, // estado 99 (auxiliar para completar la tabla)
};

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




// Función principal del scanner

Token scanner(char *lexema) {
    int estado = 0;          // estado inicial
    int c;                   // carácter actual
    int i = 0;               // índice en el buffer lexema

    while (1) {
        c = getchar();
        int col = columnaCaracter(c);
        int nuevoEstado = tablaTransicion[estado][col];

        if (nuevoEstado == -1) { // Estado de error → token inválido
            lexema[i] = '\0';
            return ERROR;
        }
        
        if (estadoFinal[nuevoEstado] != ERROR && nuevoEstado != 0) {
            // estado final alcanzado
            if (c != EOF) ungetc(c, stdin);  // devuelve el último caracter si no es EOF
            lexema[i] = '\0';
            return estadoFinal[nuevoEstado];
        }

        if (!isspace(c) && c != EOF) {
            lexema[i++] = (char)c;
        }

        estado = nuevoEstado;

        if (estado == 0 && c == EOF) {
            lexema[0] = '\0';
            return FDT;
        }
    }
}
