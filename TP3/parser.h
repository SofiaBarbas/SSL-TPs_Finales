#ifndef PARSER_H
#define PARSER_H

#include <stdbool.h>
#include <stdio.h>
#include "scanner.h"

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

// Enum de tokens unificado

typedef enum {
    // Tokens léxicos
    T_IDENTIFICADOR = 1,
    T_CONSTANTE,
    T_PROGRAMA,
    T_FIN,
    T_ENTERO,
    T_LEER,
    T_ESCRIBIR,
    T_OPERADOR,          // + - * / %
    T_ASIGNACION,        // <-
    T_PUNTO,
    T_COMA,
    T_PAREN_ABRE,
    T_PAREN_CIERRA,

    // Errores léxicos
    T_ERROR_GENERAL = 200,
    T_ERROR_ASIGNACION,
    T_ERROR_CONSTANTE,

    // Fin de archivo
    T_FDT,
} Token;



#endif