#ifndef SCANNER_H
#define SCANNER_H
#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>
#include "parser.h"

typedef enum {
    // Fin de archivo
    T_FDT = 0,

    // Tokens léxicos
    T_IDENTIFICADOR,
    T_CONSTANTE,
    // Palabras reservadas
    T_PROGRAMA,
    T_FIN,
    T_ENTERO,
    T_LEER,
    T_ESCRIBIR,
    // Operadores y símbolos
    T_MAS,        
    T_MENOS,      
    T_POR,        
    T_DIV,       
    T_MOD,        // %
    T_ASIGNACION, // <-
    T_PUNTO,
    T_COMA,
    T_PAREN_ABRE,
    T_PAREN_CIERRA,
    T_COMENTARIO,

    // Errores léxicos
    T_ERROR_GENERAL = 200,
    T_ERROR_ASIGNACION,
    T_ERROR_CONSTANTE,

} Token;

typedef enum {
    L = 0,
    D,
    PARENTESIS_ABRE,
    PARENTESIS_CIERRA,
    COMA,
    PUNTO,
    MENOS,
    MAS,
    ASTERISCO,
    BARRA,
    PORCIENTO,
    MENOR,
    NUMERAL,
    ESP,
    FDT,
    OTRO
} TipoCaracter;

#define ERROR_COMUN 200
#define ERROR_ASIGNACION 201
#define ERROR_CONSTANTE 202

int scanner(FILE* archivo);
int funcionDeTransicion(int estadoActual, int caracter);
void concatenarLexema(int caracter);
void devolverFlujo(int estadoFinalAlcanzado, int caracter, FILE* archivo);
bool estadoFinal(int estadoActual);
bool esMiembro(int arr[], int tamanio, int elemento);
int tipoDeError(int estadoActual, int caracter);
TipoCaracter tipoDeCaracter(int caracter);
void imprimirScan(int token, const char *lexema);

extern int tabla[19][16];
extern char lexema[256];
extern int posicionLexema;
extern int estadosTerminales[14];


// Tabla de palabras reservadas y tokens
extern const char* nombres_palabras_reservadas[];
extern Token tokens_palabras_reservadas[];
extern bool debo_scanear;
extern Token token_actual;

// TP3 NUEVO AGREGADO
void match(Token tok);
Token prox_token(void);
int buscar(char* lexema, const char* palabraReservada[]);
void error_sintactico(int token);
void print_error_lexico(int token, const char* lexema, int es_error);
void consumirHastaFinal(FILE* archivo);
int saltarBlancosYComentarios(FILE* archivo);
static Token map_estado_a_token(int estado);

#endif
