#include "scanner.h"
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

// Valores de los errores
#define ERROR_COMUN 16
#define ERROR_ASIGNACION 17
#define ERROR_CONSTANTE 18

int tabla [18][16]= { 
    {1, 3, 5, 6, 7, 8, 9, 10,11,12,13,14,17,0, 16,17},     //0-
    {1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2 },     //1
    {99,99,99,99,99,99,99,99,99,99,99,99,99,99,99,99},     //2+
    {17, 3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4},     //3 
    {99,99,99,99,99,99,99,99,99,99,99,99,99,99,99,99},     //4+
    {99,99,99,99,99,99,99,99,99,99,99,99,99,99,99,99},     //5+
    {99,99,99,99,99,99,99,99,99,99,99,99,99,99,99,99},     //6+
    {99,99,99,99,99,99,99,99,99,99,99,99,99,99,99,99},     //7+
    {99,99,99,99,99,99,99,99,99,99,99,99,99,99,99,99},     //8+
    {99,99,99,99,99,99,99,99,99,99,99,99,99,99,99,99},     //9+
    {99,99,99,99,99,99,99,99,99,99,99,99,99,99,99,99},     //10+
    {99,99,99,99,99,99,99,99,99,99,99,99,99,99,99,99},     //11+
    {99,99,99,99,99,99,99,99,99,99,99,99,99,99,99,99},     //12+
    {99,99,99,99,99,99,99,99,99,99,99,99,99,99,99,99},     //13+
    {17,17,17,17,17,17,15,17,17,17,17,17,17,17,17,17},     //14
    {99,99,99,99,99,99,99,99,99,99,99,99,99,99,99,99},     //15+
    {99,99,99,99,99,99,99,99,99,99,99,99,99,99,99,99},     //16+
    {99,99,99,99,99,99,99,99,99,99,99,99,99,99,99,99},     //17, deducimos que es 17+
};
//la tabla serian 18 estados y 16 clases de caracter

int estadosTerminales [14] = {2,4,5,6,7,8,9,10,11,12,13,15,16,17}; //el 17 estaba pero no es

char lexema[256]; //aqui podemos ir guardando el lexema que vamos formando
int  posicionLexema = 0;    // índice actual

int scanner(FILE* archivo){
    int caracterActual; //lo coloque int porque puede ser cualquier ASCII o EOF
    int estadoActual = 0; // estado inicial
    int estadoPrevio = 0;

    posicionLexema = 0;
    lexema[0] = '\0'; //inicializo el lexema como cadena

    //Primer Caracter   
    caracterActual = fgetc(archivo); //leo el primer caracter del archivo
    estadoPrevio = 0;
    estadoActual = funcionDeTransicion(estadoActual, caracterActual); //avanzo con el primer caracter


    if (estadoActual == FDT) return FDT; 

    concatenarLexema(caracterActual); // concateno el primer caracter

    while (!estadoFinal(estadoActual) && estadoActual != 99) { //hago un bucle para que mientras no este en el estado final y no haya error
        estadoPrevio = estadoActual;
        caracterActual = fgetc(archivo); //leo el siguiente caracter
        estadoActual = funcionDeTransicion(estadoActual, caracterActual); //actualizo el estado 
        if (estadoActual == FDT) return FDT; // Cortar inmediatamente si se detecta fin de texto
        if (estadoFinal(estadoActual)) { //si es estado final, devuelvo el flujo
            devolverFlujo(estadoActual, caracterActual, archivo);
        } else {
            //pertenece al lexema
            concatenarLexema(caracterActual);
        }
    }

    // Clasificar los errores en Error General o Error de asignación 
    if (estadoActual == 99 || estadoActual == 17) {
        int tipoError = tipoDeError(estadoActual, caracterActual);
        clasificarErrores(tipoError, lexema);
        return tipoError;
    }

    // Clasificar el identificador en Constante o Identificador
    // O clasificarlo el caracter especial detectado
    if (estadoActual == 2) clasificarIdentificador(lexema);
    else if (estadoActual >= 5 && estadoActual <= 13) {
        clasificarCaracterEspecial(lexema[0]);
    }
    return estadoActual;
}

int funcionDeTransicion(int estadoActual, int caracter) 
{ //lo que hace es pasar de estado en estado
    int columna = tipoDeCaracter(caracter);    //clasifico el carácter
    return tabla[estadoActual][columna];   //busco el próximo estado
}


void concatenarLexema(int caracter) 
{
    if (caracter == EOF) return;

    if (isspace(caracter)) return; // no guardar espacios

    if (posicionLexema + 1 < 256) { // dejar lugar para '\0'
        lexema[posicionLexema++] = (char)caracter;
        lexema[posicionLexema] = '\0';
    }
}

void devolverFlujo(int estadoFinalAlcanzado, int caracter, FILE* archivo) 
{
    if ((estadoFinalAlcanzado == 2 || estadoFinalAlcanzado == 4) && caracter != EOF) {

        ungetc(caracter, archivo); //el ultimo simbolo no pertenece al token

        if (posicionLexema > 0) {  // quitarlo del lexema
            posicionLexema--;
            lexema[posicionLexema] = '\0';
        }
    }
}

bool estadoFinal(int estadoActual)
{
    return esMiembro(estadosTerminales, 14, estadoActual);
}

bool esMiembro(int arr[], int tamanio, int elemento) 
{
    for (int i = 0; i < tamanio; i++) {
        if (arr[i] == elemento) {
            return true;
        }
    }
    return false;
}

int tipoDeError(int estadoActual, int caracter) {
    // Error de constante: estabas en estado 3 (constante) y apareció letra
    if (estadoActual == 3 && isalpha(caracter)) {
        return ERROR_CONSTANTE;
    }

    // Error de asignación: estabas en 14 (después de '<') y no vino '-'
    if (estadoActual == 14 && caracter != '-') {
        return ERROR_ASIGNACION;
    }

    // Cualquier otro símbolo inválido
    return ERROR_COMUN;
}

int tipoDeCaracter(int caracter) {
    if (caracter == EOF)        return FDT;
    if (isalpha(caracter))      return L;
    if (isdigit(caracter))      return D;
    switch (caracter) {
        case '(': return PARENTESIS_ABRE;
        case ')': return PARENTESIS_CIERRA;
        case ',': return COMA;
        case '.': return PUNTO;               
        case '-': return MENOS;
        case '+': return MAS;
        case '*': return ASTERISCO;
        case '/': return BARRA;
        case '%': return PORCIENTO;
        case '<': return MENOR;               
        case '#': return NUMERAL;              
        default:  return isspace(caracter) ? ESP : OTRO;
    }
}

// Nuevas funciones 

int clasificarErrores(int tipoError, const char* lexema){
    switch (tipoError) {
        case ERROR_ASIGNACION:
            fprintf(stderr, "ERROR_ASIGNACION: vino '<' sin '-'\n");
            break;
        case ERROR_CONSTANTE:
            fprintf(stderr, "ERROR_CONSTANTE: \"%s\"\n", lexema);
            break;
        default:
            fprintf(stderr, "ERROR_COMUN: \"%s\"\n", lexema);
            break;
    }
    return tipoError;
}

void clasificarIdentificador(char* lexema){
    if(esIdentificador(lexema)){
        printf("Identficador '%s'\n", lexema);
    }
    if(esConstante(lexema)){
        printf("Constante '%s'\n", lexema);
    }
}

bool esIdentificador(char* lexema){
    if (lexema[0] == '\0' || !isalpha(lexema[0])) {
        return false;
    }
    for (int i = 1; lexema[i] != '\0'; i++) {
        if (!isalnum(lexema[i])) {
            return false;
        }
    }
    for (int i = 1; lexema[i] != '\0'; i++) {
        if (!isalnum(lexema[i])) {
            return false;
        }
    }
    return true;
}

bool esConstante(const char* cadena) {
    for (int i = 0; cadena[i] != '\0'; i++) {
        if (!isdigit(cadena[i])) {
            return false; 
        }
    }
    return true;
}

void clasificarCaracterEspecial(char c) {
    switch(c) {
        case '(': printf("Paréntesis que abre '%c'\n", c); break;
        case ')': printf("Paréntesis que cierra '%c'\n", c); break;
        case '.': printf("Punto '%c'\n", c); break;
        case ',': printf("Coma '%c'\n", c); break;
        case '<': printf("Menor '%c'\n", c); break;
        case '-': printf("Menos '%c'\n", c); break;
        case '*': printf("Multiplicación '%c'\n", c); break;
        case '+': printf("Más '%c'\n", c); break;
        case '/': printf("División '%c'\n", c); break;
        case '#': printf("Numeral '%c'\n", c); break;
        case '%': printf("Porcentaje '%c'\n", c); break;
    }
}