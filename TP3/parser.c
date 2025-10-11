#include <stdio.h>
#include <string.h>    // <- por strcmp
#include "scanner.h"
#include "parser.h"

Token token_actual;

void parser(void) {
    programa();
}

//programa : PROGRAMA IDENTIFICADOR listaSentencias FIN
void programa() {
    match(PROGRAMA);
    match(IDENTIFICADOR);
    listaSentencias();
    match(FIN);
}

//listaSentencias : { sentencia }
void listaSentencias() {
    // primera sentencia (opcional)
    if (prox_token()==ENTERO || prox_token()==IDENTIFICADOR ||
        prox_token()==LEER   || prox_token()==ESCRIBIR) {
        sentencia();
    } else {
        return;
    }

    // resto de sentencias
    while (prox_token() != FIN) {
        int t = prox_token();  // cache
        switch (t) {
            case IDENTIFICADOR:
            case ENTERO:
            case LEER:
            case ESCRIBIR:
                sentencia();
                break;
            default:
                match(prox_token());
                break;
        }
    }
}

/* sentencia :
 ENTERO IDENTIFICADOR .
 | IDENTIFICADOR ASGNACION expresion .
 | LEER ( listaIdentificadores ) .
 | ESCRIBIR ( listaExpresiones ) .
 */
void sentencia() {
    token tok = prox_token();
    switch (tok) {
    case ENTERO:
        match(ENTERO);
        match(IDENTIFICADOR);
        match(CARACTERPUNTUACION); // '.'
        printf("Sentencia declaracion\n");
        break;

    case IDENTIFICADOR:
        match(IDENTIFICADOR);
        match(ASGNACION);          // <-
        expresion();
        match(CARACTERPUNTUACION); // '.'
        printf("Sentencia asignacion\n");
        break;

    case LEER:
        match(LEER);
        match(CARACTERPUNTUACION); // '('
        listaIdentificadores();
        match(CARACTERPUNTUACION); // ')'
        match(CARACTERPUNTUACION); // '.'
        printf("Sentencia leer\n");
        break;

    case ESCRIBIR:
        match(ESCRIBIR);
        match(CARACTERPUNTUACION); // '('
        listaExpresiones();
        match(CARACTERPUNTUACION); // ')'
        match(CARACTERPUNTUACION); // '.'
        printf("Sentencia escribir\n");
        break;

    default:
        error_sintactico(tok);
        break;
    }
}

// <listaIdentificadores> -> IDENTIFICADOR { , IDENTIFICADOR }
void listaIdentificadores() {
    match(IDENTIFICADOR);
    while (prox_token() == CARACTERPUNTUACION && strcmp(lexema, ",") == 0) {
        match(CARACTERPUNTUACION);   // ','
        match(IDENTIFICADOR);
    }
}

//<listaExpresiones> -> expresion { , expresion }
void listaExpresiones() {
    expresion();
    while (prox_token() == CARACTERPUNTUACION && strcmp(lexema, ",") == 0) {
        match(CARACTERPUNTUACION);
        expresion();
    }
}

//<expresion> -> termino { (+ | -) termino }
static void expresion(void) {
    termino();
    while (prox_token() == OPERADOR &&
        (strcmp(lexema, "+") == 0 || strcmp(lexema, "-") == 0)) {
        match(OPERADOR);
        termino();
    }
}

//termino : primaria { (*|/|%) primaria }
static void termino(void) {
    primaria();
    while (prox_token() == OPERADOR &&
          (strcmp(lexema, "*") == 0 || strcmp(lexema, "/") == 0 || strcmp(lexema, "%") == 0)) {
        match(OPERADOR);            
        primaria();
    }
}

/* primaria : IDENTIFICADOR
            | CONSTANTE
            | '(' expresion ')'
            | '-' primaria       (menos unario, mayor precedencia) */
static void primaria(void) {
    switch (prox_token()) {
    case IDENTIFICADOR:
        match(IDENTIFICADOR);
        break;

    case CONSTANTE:
        match(CONSTANTE);
        break;

    case CARACTERPUNTUACION:
        /* esperamos '(' expresion ')' */
        if (strcmp(lexema, "(") == 0) {
            match(CARACTERPUNTUACION);     // '('
            expresion();
            if (prox_token() != CARACTERPUNTUACION || strcmp(lexema, ")") != 0) {
                error_sintactico(prox_token());
            }
            match(CARACTERPUNTUACION);     // ')'
            break;
        }
        /* si llegó otra puntuación acá, es error */
        error_sintactico(CARACTERPUNTUACION);
        break;

    case OPERADOR:
        /* menos unario: '-' primaria */
        if (strcmp(lexema, "-") == 0) {
            match(OPERADOR);               // '-'
            primaria();                    // unario con mayor precedencia
            break;
        }
        /* cualquier otro operador acá es error */
        error_sintactico(OPERADOR);
        break;

    default:
        error_sintactico(prox_token());
        break;
    }
}
