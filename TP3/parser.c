#include "parser.h"

void parser() {
    programa();
    match(T_FDT);
}

//programa : PROGRAMA IDENTIFICADOR listaSentencias FIN
void programa() {
    match(T_PROGRAMA);
    match(T_IDENTIFICADOR);
    printf("Programa: %s\n", lexema);
    listaSentencias();
    match(T_FIN);
    printf("fin\n");
}

//listaSentencias : sentencia o listaSentencias sentencia
void listaSentencias() {
    // la primera es obligatoria
    sentencia();

    // resto opcional
    while (prox_token() == T_ENTERO ||
           prox_token() == T_IDENTIFICADOR ||
           prox_token() == T_LEER ||
           prox_token() == T_ESCRIBIR) {
        sentencia();
    }
}

/* sentencia :
entero IDENTIFICADOR .
IDENTIFICADOR <- expresion .
LEER ( listaIdentificadores ) .
ESCRIBIR ( listaExpresiones ) .
 */
void sentencia() {
    Token tok = prox_token();
    
    switch (tok) {
        case T_ENTERO:
            printf("Sentencia declaración\n");
            match(T_ENTERO);
            match(T_IDENTIFICADOR);
            match(T_PUNTO);
            break;
            
        case T_IDENTIFICADOR:
            printf("Sentencia asignación\n");
            match(T_IDENTIFICADOR);
            match(T_ASIGNACION);
            expresion();
            match(T_PUNTO);
            break;

        case T_LEER:
            printf("Sentencia leer\n");
            match(T_LEER);
            match(T_PAREN_ABRE);
            listaIdentificadores();
            match(T_PAREN_CIERRA);
            match(T_PUNTO);
            break;
            
        case T_ESCRIBIR:
            printf("Sentencia escribir\n");
            match(T_ESCRIBIR);
            match(T_PAREN_ABRE);
            listaExpresiones();
            match(T_PAREN_CIERRA);
            match(T_PUNTO);
            break;
            
        default:
            error_sintactico(tok);
            break;
    }
}


//listaIdentificadores: IDENTIFICADOR o listaIdentificadores , identificador
void listaIdentificadores() {
    match(T_IDENTIFICADOR);

    while (prox_token() == T_COMA) {
        match(T_COMA);
        match(T_IDENTIFICADOR);
    }
}

//listaExpresiones: expresion o listaExpresiones , identificador
void listaExpresiones() {
    expresion();

    while (prox_token() == T_COMA) {
        match(T_COMA);
        expresion();
    }
}


//expresion: termino o expresion + termino o expresion - termino
void expresion() {
    termino();
    while (prox_token() == T_MAS || prox_token() == T_MENOS) {
        if (prox_token() == T_MAS) {
            match(T_MAS);
        } else {
            match(T_MENOS);
        }
        termino();
    }
}

//termino : primaria o termino * primaria o termino/primaria o termino%primaria
void termino(void) {
    primaria();
    while (prox_token() == T_POR || prox_token() == T_DIV || prox_token() == T_MOD) {
        if (prox_token() == T_POR) {
            match(T_POR);
        } else if (prox_token() == T_DIV) {
            match(T_DIV);
        } else {
            match(T_MOD);
        }
        primaria();
    }
}

/* primaria : 
identificador
constante
(expresion)
-expresion*/
void primaria(void) {
    switch (prox_token()) {
        case T_IDENTIFICADOR:
            match(T_IDENTIFICADOR);
            break;

        case T_CONSTANTE:
            match(T_CONSTANTE);
            break;

        case T_PAREN_ABRE:
            match(T_PAREN_ABRE);
            expresion();
            match(T_PAREN_CIERRA);
            break;

        case T_MENOS:
            match(T_MENOS);
            // Por convención del Mini, el menos unario aplica a una expresión
            expresion();
            break;

        default:
            error_sintactico(prox_token());
            break;
    }
}