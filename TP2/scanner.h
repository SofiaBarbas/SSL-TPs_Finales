#ifndef SCANNER_H
#define SCANNER_H
#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>

typedef enum {
    TOKEN_IDENTIFICADOR = 2,
    TOKEN_CONSTANTE = 4,
    TOKEN_PARENTESIS_ABRE = 5,
    TOKEN_PARENTESIS_CIERRA = 6,
    TOKEN_COMA = 7,
    TOKEN_PUNTO = 8,
    TOKEN_MENOS = 9,
    TOKEN_MAS = 10,
    TOKEN_ASTERISCO = 11,
    TOKEN_BARRA = 12,
    TOKEN_PORCIENTO = 13,
    TOKEN_ASIGNACION = 15,
    TOKEN_FDT = 16,
    TOKEN_ERROR_GENERAL = 200,
    TOKEN_ERROR_ASIGNACION = 201,
    TOKEN_ERROR_CONSTANTE = 202
} Token;

typedef enum {
    ESTADO_INICIAL = 0,
    ESTADO_REC_ID = 1,
    ESTADO_ID_FINAL = 2,
    ESTADO_REC_CONST = 3,
    ESTADO_CONST_FINAL = 4,
    ESTADO_PARENTESIS_ABRE = 5,
    ESTADO_PARENTESIS_CIERRA = 6,
    ESTADO_COMA = 7,
    ESTADO_PUNTO = 8,
    ESTADO_MENOS = 9,
    ESTADO_MAS = 10,
    ESTADO_ASTERISCO = 11,
    ESTADO_BARRA = 12,
    ESTADO_PORCIENTO = 13,
    ESTADO_REC_ASIGNACION = 14,
    ESTADO_ASIGNACION_FINAL = 15,
    ESTADO_FDT = 16,
    ESTADO_ERROR_DETECTADO = 17,
    ESTADO_ERROR_FINAL = 18,
    ESTADO_TRAP = 99
} Estado;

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

extern char lexema[256];
extern int posicionLexema;
extern int estadosTerminales[14];

#endif
