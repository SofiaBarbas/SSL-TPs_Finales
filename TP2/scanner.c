#include "scanner.h"

int tabla [19][16]= { 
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
    {18,18,18,18,18,18,18,18,18,18,18,18,17,18,18,17},     // 17
    {99,99,99,99,99,99,99,99,99,99,99,99,99,99,99,99},     // 18
};
//la tabla serian 18 estados y 16 clases de caracter

int estadosTerminales[14] = {
    ESTADO_ID_FINAL, ESTADO_CONST_FINAL, ESTADO_PARENTESIS_ABRE, ESTADO_PARENTESIS_CIERRA,
    ESTADO_COMA, ESTADO_PUNTO, ESTADO_MENOS, ESTADO_MAS, ESTADO_ASTERISCO, ESTADO_BARRA,
    ESTADO_PORCIENTO, ESTADO_ASIGNACION_FINAL, ESTADO_FDT, ESTADO_ERROR_FINAL
};

char lexema[256]; //aqui podemos ir guardando el lexema que vamos formando
int  posicionLexema = 0;    // índice actual

int scanner(FILE* archivo) {
    int caracterActual; //lo coloque int porque puede ser cualquier ASCII o EOF
    int estadoActual = ESTADO_INICIAL; // estado inicial
    int estadoPrevio = ESTADO_INICIAL;

    posicionLexema = 0;
    lexema[0] = '\0'; //inicializo el lexema como cadena

    //Primer Caracter   
    caracterActual = fgetc(archivo); //leo el primer caracter del archivo
    estadoPrevio = ESTADO_INICIAL;
    estadoActual = funcionDeTransicion(estadoActual, caracterActual); //avanzo con el primer caracter
    concatenarLexema(caracterActual); // concateno el primer caracter

    while (!estadoFinal(estadoActual) && estadoActual != ESTADO_TRAP) {
        estadoPrevio = estadoActual;
        caracterActual = fgetc(archivo);
        estadoActual = funcionDeTransicion(estadoActual, caracterActual);

        if (estadoFinal(estadoActual)) {
            devolverFlujo(estadoActual, caracterActual, archivo);
            
            if (estadoActual == ESTADO_ERROR_FINAL) {
                return tipoDeError(estadoPrevio, caracterActual);
            }
        } else {
            concatenarLexema(caracterActual);
        }

    }

    //con esta funcion manejamos los errores
    if (estadoActual == ESTADO_TRAP) {
        ungetc(caracterActual, archivo); //devuelvo el caracter que no me sirvio
        int tipoError = tipoDeError(estadoPrevio, caracterActual);  
        return tipoError;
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
    if ((estadoFinalAlcanzado == ESTADO_ID_FINAL || estadoFinalAlcanzado == ESTADO_CONST_FINAL || estadoFinalAlcanzado == ESTADO_ERROR_FINAL) && caracter != EOF) {
        // Este caracter NO pertenece al token: se devuelve al flujo
        ungetc(caracter, archivo);
        // y NO se toca el lexema (no hay nada que “deshacer”).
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

int tipoDeError(int estadoPrevio, int caracter) {
    // Si el lexema empieza con '<' y NO es '<-' => error de asignación
    if (lexema[0] == '<' && lexema[1] != '-') {
        return TOKEN_ERROR_ASIGNACION;
    }

    // Si querés mantener "error de constante":
    if (estadoPrevio == ESTADO_REC_CONST && isalpha(caracter)) {
        return TOKEN_ERROR_CONSTANTE;
    }

    // Cualquier otro símbolo inválido
    return TOKEN_ERROR_GENERAL;
}

TipoCaracter tipoDeCaracter(int caracter) {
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

