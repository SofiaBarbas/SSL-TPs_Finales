#ifndef PARSER_H
#define PARSER_H

#include <stdbool.h>
#include <stdio.h>
#include "scanner.h"
typedef enum {
    T_PROGRAMA = 1, T_ENTERO, T_LEER, T_ESCRIBIR, T_FIN,
    T_IDENT, T_CONSTANTE,
    T_PA, T_PC, T_COMA, T_PUNTO, T_ASIG, T_MAS, T_MENOS, T_POR, T_DIV, T_MOD, T_MENOR, T_NUMERAL,
    T_FDT, T_DESCONOCIDO
} Token;

extern Token token_actual;

void parser(void); //Punto de entrada del parser
Token proximo_token(void); //obtiene el siguiente lexema
// esta funcion genera conflicto fue definida en scanner.h void match(Token t); //verifica que token_actual sea el esperado
//void error_sintactico(Token inesperado); //mostrar error
const char* nombre_token(Token t); //devuelve el nombre del token

void sentencia_declaracion(void); //declaracion de variables
void sentencia_leer(void); //sentencia de lectura
void sentencia_escribir(void); //sentencia de escritura
void sentencia_asignacion(void); //sentencia de asignacion
void listaIdentificadores(void);    //lista de identificadores separados por comas
void listaExpresiones(void); // lista de expresiones separadas por comas
void static expresion(void); //analiza expresiones
void static termino(void); //analiza terminos tipo multiplicacion y division
void factor(void); //analiza factores

// Funciones que se agregan 
void programa();
void listaSentencias();
void sentencia();
static void primaria(void);

#endif