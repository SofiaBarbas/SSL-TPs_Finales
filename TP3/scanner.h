#ifndef SCANNER_H
#define SCANNER_H
#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>

#define L 0
#define D 1
#define PARENTESIS_ABRE 2
#define PARENTESIS_CIERRA 3
#define COMA 4
#define PUNTO 5
#define MENOS 6
#define MAS 7
#define ASTERISCO 8
#define BARRA 9
#define PORCIENTO 10
#define MENOR 11
#define NUMERAL 12
#define ESP 13
#define FDT 14
#define OTRO 15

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
int tipoDeCaracter(int caracter);
int clasificarErrores(int tipoError, const char* lexema);
bool esIdentificador(char* lexema);
bool esConstante(const char* cadena);
void clasificarCaracterEspecial(char c);
void imprimir(int token, const char *lexema);

extern int tabla[19][16];
extern char lexema[256];
extern int posicionLexema;
extern int estadosTerminales[14];

#endif
