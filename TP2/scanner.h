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
