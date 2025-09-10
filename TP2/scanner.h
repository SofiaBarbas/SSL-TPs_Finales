#ifndef SCANNER_H
#define SCANNER_H
#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>

enum {
    T_IDENT = 100,
    T_CONST,
    T_PAR_ABRE,
    T_PAR_CIERRA,
    T_COMA,
    T_PUNTO,
    T_MENOS,
    T_MAS,
    T_MULT,
    T_DIV,
    T_MOD,
    T_ASIGN,
    T_FDT,        // ← ESTE es el que usás en main
    // Errores
    E_COMUN = 200,
    E_ASIGN,
    E_CONST
};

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

extern char lexema[256];
extern int posicionLexema;
extern int estadosTerminales[14];

#endif
