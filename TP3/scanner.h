#ifndef SCANNER_H
#define SCANNER_H
#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>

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

// TP3 NUEVO AGREGADO
void match(enum token tok);
enum token prox_token(void);
extern bool debo_scanear;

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

enum token tokens_palabras_reservadas[] = { PROGRAMA, FIN, ENTERO, LEER, ESCRIBIR };

#endif
