#include "scanner.h"
#include <string.h>
#include "parser.h"


// Enum de las palabras reservadas
Token tokens_palabras_reservadas[] = {T_PROGRAMA, T_FIN, T_ENTERO, T_LEER, T_ESCRIBIR };

// Arreglo de las palabras reservadas
const char* nombres_palabras_reservadas[] = {"programa", "fin", "entero", "leer", "escribir"};

// Variable bool
bool debo_scanear = true;
Token token_actual;

static Token map_estado_a_token(int estado);

// Valores de los errores
#define ERROR_COMUN 200
#define ERROR_ASIGNACION 201
#define ERROR_CONSTANTE 202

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

int estadosTerminales[14] = {2,4,5,6,7,8,9,10,11,12,13,15,16,18};

char lexema[256]; //aqui podemos ir guardando el lexema que vamos formando
int  posicionLexema = 0;    // índice actual

int scanner(FILE* archivo) {
    int caracterActual; //lo coloque int porque puede ser cualquier ASCII o EOF
    int estadoActual = 0; // estado inicial
    int estadoPrevio = 0;

    posicionLexema = 0;
    lexema[0] = '\0'; //inicializo el lexema como cadena

     if (saltarBlancosYComentarios(archivo) == EOF) {
        return T_FDT;   // si tu enum/contrato usa T_FDT; si no, devolvé lo que uses para EOF
    }

    //Primer Caracter   
    caracterActual = fgetc(archivo); //leo el primer caracter del archivo
    estadoPrevio = 0;
    estadoActual = funcionDeTransicion(estadoActual, caracterActual); //avanzo con el primer caracter
    concatenarLexema(caracterActual); // concateno el primer caracter

    while (!estadoFinal(estadoActual) && estadoActual != 99) {
        estadoPrevio = estadoActual;
        caracterActual = fgetc(archivo);
        estadoActual = funcionDeTransicion(estadoActual, caracterActual);

        if (estadoFinal(estadoActual)) {
            devolverFlujo(estadoActual, caracterActual, archivo);
            
            if (estadoActual == 18) {
                return tipoDeError(estadoPrevio, caracterActual);
            }
        } else {
            concatenarLexema(caracterActual);
        }

    }

    //con esta funcion manejamos los errores
    if (estadoActual == 99) {
        ungetc(caracterActual, archivo); //devuelvo el caracter que no me sirvio
        int tipoError = tipoDeError(estadoPrevio, caracterActual);  
        return tipoError;
    }
    return map_estado_a_token(estadoActual);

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
    if ((estadoFinalAlcanzado == 2 || estadoFinalAlcanzado == 4 || estadoFinalAlcanzado == 18) && caracter != EOF) {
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
        return T_ERROR_ASIGNACION;
    }

    // Si querés mantener "error de constante":
    if (estadoPrevio == 3 && isalpha(caracter)) {
        return T_ERROR_CONSTANTE;
    }

    // Cualquier otro símbolo inválido
    return T_ERROR_GENERAL;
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

// Imprimir mensajes del TP2 - MENSAJES DE ESCANER 

void imprimirScan(int token, const char *lx) {
    switch (token) {
        case T_IDENTIFICADOR:  printf("Identificador '%s'\n", lx); break;
        case T_CONSTANTE:      printf("Constante '%s'\n", lx); break;
        case T_PAREN_ABRE:     printf("Paréntesis que abre '('\n"); break;
        case T_PAREN_CIERRA:   printf("Paréntesis que cierra ')'\n"); break;
        case T_COMA:           printf("Coma ','\n"); break;
        case T_PUNTO:          printf("Punto '.'\n"); break;
        case T_MENOS:          printf("Menos '-'\n"); break;
        case T_MAS:            printf("Más '+'\n"); break;
        case T_POR:            printf("Multiplicación '*'\n"); break;
        case T_DIV:            printf("Barra '/'\n"); break;
        case T_MOD:            printf("Por ciento '%%'\n"); break;
        case T_ASIGNACION:     printf("Asignación '<-'\n"); break;
        case T_ERROR_GENERAL:      printf("Error general '%s'\n", lx); break;
        case T_ERROR_ASIGNACION:   printf("Error en asignación: solo vino '<'\n"); break;
        case T_ERROR_CONSTANTE:    printf("Error de constante '%s'\n", lx); break;
        default: break;
    }
}


// Funciones nuevas del TP3
// Imprimir mensajes del TP3 - MENSAJES DEL PARSER

void error_sintactico(int token){
    if (token >= 200 && token <= 202){
        switch (token) {
            case 200: printf("Error general \'%s\'\n", lexema); break;          // ERROR_COMUN
            case 201: printf("Error en asignación solo vino '<'\n"); break;     // ERROR_ASIGNACION
            case 202: printf("Error de constante \'%s\'\n", lexema); break;     // ERROR_CONSTANTE
            default: break;
        }
    }
    print_error_lexico(token, lexema, 1);
}

void print_error_lexico(int token, const char* lx, int es_error) {
    if (es_error) printf("Error Sintáctico, no se esperaba el token ");
    switch (token) {
        case T_IDENTIFICADOR:  printf("Identificador ('%s')", lx); break;
        case T_CONSTANTE:      printf("Constante ('%s')", lx); break;
        case T_PROGRAMA:       printf("Palabra reservada ('%s')", lx); break;
        case T_FIN:            printf("Palabra reservada ('%s')", lx); break;
        case T_ENTERO:         printf("Palabra reservada ('%s')", lx); break;
        case T_LEER:           printf("Palabra reservada ('%s')", lx); break;
        case T_ESCRIBIR:       printf("Palabra reservada ('%s')", lx); break;
        case T_ASIGNACION:     printf("Asignación ('%s')", lx); break;
        case T_PUNTO:          printf("Punto ('%s')", lx); break;
        case T_COMA:           printf("Coma ('%s')", lx); break;
        case T_PAREN_ABRE:     printf("Abrir paréntesis ('%s')", lx); break;
        case T_PAREN_CIERRA:   printf("Cerrar paréntesis ('%s')", lx); break;
        case T_MAS:            printf("Operador suma ('%s')", lx); break;
        case T_MENOS:          printf("Operador resta ('%s')", lx); break;

        case 200: printf("Error general '%s'", lx); break;
        case 201: printf("Error en asignación solo vino '<'"); break;
        case 202: printf("Error de constante '%s'", lx); break;

        default: break;
    }
    if (es_error) printf("\n");
}


void match(Token tok){
    if(tok != prox_token())
        error_sintactico(prox_token());
    debo_scanear = true ; 
}

Token prox_token(void) {
    if (debo_scanear) {
        token_actual = scanner(stdin);

        // (si tu scanner devuelve T_COMENTARIO, salta comentarios sin imprimir)
        while (token_actual == T_COMENTARIO) {
            token_actual = scanner(stdin);
        }

        // errores léxicos
        while (token_actual >= 200) {
            print_error_lexico(token_actual, lexema, 0);
            putchar('\n');                
            token_actual = scanner(stdin);

            while (token_actual == T_COMENTARIO) {
                token_actual = scanner(stdin);
            }
        }

        debo_scanear = false;

        if (token_actual == T_IDENTIFICADOR) {
            int idx = buscar(lexema, nombres_palabras_reservadas);
            if (idx != -1) token_actual = tokens_palabras_reservadas[idx];
        }
    }
    return token_actual;
}


int buscar(char* lexema, const char* palabraReservada[]) {
    for(int i = 0; i < 5; i++) {
        if(strcmp(lexema, palabraReservada[i]) == 0) {
            return i; // índice de la palabra reservada
        }
    }
    return -1; // no es palabra reservada
}

static Token map_estado_a_token(int estado) {
    switch (estado) {
        case 2:  return T_IDENTIFICADOR;
        case 4:  return T_CONSTANTE;
        case 5:  return T_PAREN_ABRE;
        case 6:  return T_PAREN_CIERRA;
        case 7:  return T_COMA;
        case 8:  return T_PUNTO;
        case 9:  return T_MENOS;
        case 10: return T_MAS;
        case 11: return T_POR;
        case 12: return T_DIV;
        case 13: return T_MOD;
        case 15: return T_ASIGNACION;
        case 16: return T_FDT;          
        default: return T_ERROR_GENERAL;
    }
}


void consumirHastaFinal(FILE* archivo) {
    int c;
    while ((c = fgetc(archivo)) != '\n' && c != EOF) { /* nada */ }
}

int saltarBlancosYComentarios(FILE* archivo) {
    int c = fgetc(archivo);

    while (c != EOF) {
        //blancos 
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
            c = fgetc(archivo);
            continue;
        }
        //comentarios
        if (c == '#') {
            consumirHastaFinal(archivo);
            c = fgetc(archivo);
            continue;
        }
        // primer carácter útil del próximo token
        ungetc(c, archivo);
        return 0;                 // ok, encontrado
    }
    return EOF;                   // no hay más, EOF
}

