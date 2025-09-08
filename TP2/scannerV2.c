#include "scanner.h"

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

int tabla [18][16]; //la tabla serian 18 estados y 16 clases de caracter 
int estadosTerminales [14] = {2,4,5,6,7,8,9,10,11,12,13,15,16,17};

char lexema[256]; //aqui podemos ir guardando el lexema que vamos formando
int  posicionLexema = 0;    // índice actual

int scanner(FILE *archivo){
    int caracterActual; //lo coloque int porque puede ser cualquier ASCII o EOF
    int estadoActual = 0; // estado inicial
    int estadoPrevio = 0;

    posicionLexema = 0;
    lexema[0] = '\0'; //inicializo el lexema como cadena

    //Primer Caracter   
    caracterActual = fgetc(archivo); //leo el primer caracter del archivo
    estadoPrevio = 0;
    estadoActual = funcionDeTransicion(estadoActual, caracterActual); //avanzo con el primer caracter
    concatenarLexema(caracterActual); // concateno el primer caracter

    while (!estadoFinal(estadoActual) && estadoActual != 99) { //hago un bucle para que mientras no este en el estado final y no haya error
        estadoPrevio = estadoActual;
        caracterActual = fgetc(archivo); //leo el siguiente caracter
        estadoActual = funcionDeTransicion(estadoActual, caracterActual); //actualizo el estado 

        if (estadoFinal(estadoActual)) { //si es estado final, devuelvo el flujo
            devolverFlujo(estadoActual, caracterActual, archivo);
        } else {
            //pertenece al lexema
            concatenarLexema(caracterActual);
        }
    }

    //con esta funcion manejamos los errores
    if (estadoActual == 99) {
        int tipoError = tipoDeError(estadoActual, caracterActual);
        return tipoError;
    }

    //el estado de error es 17 .
    if (estadoActual == 17) {
        // Distingo el tipo de error usando el estado
        return tipoDeError(estadoPrevio, caracterActual);
    }

    return estadoActual;
}

int funcionDeTransicion(int estadoActual, int caracter) 
{ //lo que hace es pasar de estado en estado
    int columna = tipoDeCaracter(caracter);    //clasifico el carácter
    return tabla[estadoActual][columna];   //busco el próximo estado
}


void concatenarLexema(int caracter  ) 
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

bool esMiembro(int arr[], int tamaño, int elemento) 
{
    for (int i = 0; i < tamaño; i++) {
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
