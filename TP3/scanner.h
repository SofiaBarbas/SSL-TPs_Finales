#ifndef SCANNER_H
#define SCANNER_H
#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>
#include "parser.h"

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
int clasificarErrores(int tipoError, const char* lexema);
bool esIdentificador(char* lexema);
bool esConstante(const char* cadena);
void clasificarCaracterEspecial(char c);
void imprimir(int token, const char *lexema);

extern int tabla[19][16];
extern char lexema[256];
extern int posicionLexema;
extern int estadosTerminales[14];


// Tabla de palabras reservadas y tokens

typedef enum {
    IDENTIFICADOR = 0,
    CONSTANTE,
    PROGRAMA,   
    FIN,
    ENTERO,
    LEER,
    ESCRIBIR,
    OPERADOR,
    ASGNACION,
    CARACTERPUNTUACION
} token;

extern token tokens_palabras_reservadas[];

// TP3 NUEVO AGREGADO
void match(token tok);
token prox_token(void);
int buscar(char* lexema, const char* palabraReservada[]);
void error_sintactico(int token);
void print_error_lexico(int token);
extern bool debo_scanear;


#endif
