#ifndef SCANNER_H
#define SCANNER_H
#include <stdio.h>
#include <stdbool.h>

// Constantes para los estados finales (lo que devuelve scanner())
#define IDENTIFICADOR_ESTADO 2
#define CONSTANTE_ESTADO 4
#define PARENTESIS_ABRE_ESTADO 5
#define PARENTESIS_CIERRA_ESTADO 6
#define COMA_ESTADO 7
#define PUNTO_ESTADO 8
#define MENOS_ESTADO 9
#define MAS_ESTADO 10
#define ASTERISCO_ESTADO 11
#define BARRA_ESTADO 12
#define PORCIENTO_ESTADO 13
#define ASIGNACION_ESTADO 15
#define FDT_ESTADO 16
#define ERROR_COMUN_ESTADO 16
#define ERROR_ASIGNACION_ESTADO 17
#define ERROR_CONSTANTE_ESTADO 18

int scanner(FILE* archivo);

int funcionDeTransicion(int estadoActual, int caracter);
void concatenarLexema(int caracter);
void devolverFlujo(int estadoFinalAlcanzado, int caracter, FILE* archivo);
bool estadoFinal(int estadoActual);
bool esMiembro(int arr[], int tamanio, int elemento);
int tipoDeError(int estadoActual, int caracter);
int tipoDeCaracter(int caracter);
int clasificarErrores(int tipoError, const char* lexema);
void clasificarIdentificador(char* lexema);
bool esIdentificador(char* lexema);
bool esConstante(const char* cadena);
void clasificarCaracterEspecial(char c);

extern char lexema[256];
extern int posicionLexema;
extern int estadosTerminales[14];

#endif