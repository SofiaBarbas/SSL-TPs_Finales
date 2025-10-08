#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "parser.h"
#include "scanner.h" // contiene extern char lexema[] y prototipo int scanner(FILE*)

Token token_actual;

static bool debo_escanear = true;

// Prototipos internos
static Token mapear_scanner_a_token(int codigo_scanner);
Token proximo_token(void); // implementación requerida por el header
void match(Token t);
void error_sintactico(Token inesperado, const char* esperado);

static Token mapear_scanner_a_token(int codigo_scanner) {
    switch (codigo_scanner) {
        case 2:  // estado terminal para identificador (o palabra reservada)
            // Se manejará fuera (en proximo_token) para detectar palabras reservadas
            return T_IDENT;
        case 4:  // constante numérica
            return T_CONSTANTE;
        case 5:  return T_PA;      // '('
        case 6:  return T_PC;      // ')'
        case 7:  return T_COMA;    // ','
        case 8:  return T_PUNTO;   // '.'
        case 9:  return T_MENOS;   // '-'
        case 10: return T_MAS;     // '+'
        case 11: return T_POR;     // '*'
        case 12: return T_DIV;     // '/'
        case 13: return T_MOD;     // '%'
        case 15: return T_ASIG;    // '<-' (asignación de dos caracteres)
        case 16: return T_FDT;     // EOF / FDT
        case 18: return T_NUMERAL; // '#'
        default:
            return T_DESCONOCIDO;
    }
}

Token proximo_token(void)
{
    if (!debo_escanear) {
        return token_actual;
    }
    int codigo;
    while (true) {
        codigo = scanner(stdin);
        if (codigo >= 200) {
            // Mostrar error léxico
            if (codigo == ERROR_ASIGNACION) {
                fprintf(stderr, "Error léxico: asignación mal formada cerca de '%s'\n", lexema);
            } else if (codigo == ERROR_CONSTANTE) {
                fprintf(stderr, "Error léxico: constante mal formada cerca de '%s'\n", lexema);
            } else {
                fprintf(stderr, "Error léxico: símbolo inválido cerca de '%s' (código %d)\n", lexema, codigo);
            }
            // seguir para pedir otro token
            continue;
        }
        Token t = mapear_scanner_a_token(codigo);
        // Si es identificador, comprueba si es palabra reservada
        if (t == T_IDENT) {
            // lexema es el buffer global del scanner con el lexema actual
            if (strcmp(lexema, "programa") == 0)   t = T_PROGRAMA;
            else if (strcmp(lexema, "entero") == 0) t = T_ENTERO;
            else if (strcmp(lexema, "leer") == 0)   t = T_LEER;
            else if (strcmp(lexema, "escribir") == 0) t = T_ESCRIBIR;
            else if (strcmp(lexema, "fin") == 0)    t = T_FIN;
        }
        token_actual = t;
        debo_escanear = false;
        return token_actual;
    }
}


void match(Token t)
{
    Token actual = proximo_token();
    if (actual != t) {
        error_sintactico(actual, nombre_token(t));
        // intentar recuperación: avanzar 1 token
        debo_escanear = true;
        proximo_token();
    } else {
        // consumimos el token y dejamos listo para escanear el siguiente
        debo_escanear = true;
    }
}


void error_sintactico(Token inesperado, const char* esperado)
{
    fprintf(stderr, "Error sintáctico: se encontró %s pero se esperaba %s. (lexema='%s')\n",
            nombre_token(inesperado), esperado, lexema);
}


const char* nombre_token(Token t)
{
    switch (t) {
        case T_PROGRAMA: return "PROGRAMA";
        case T_ENTERO: return "ENTERO";
        case T_LEER: return "LEER";
        case T_ESCRIBIR: return "ESCRIBIR";
        case T_FIN: return "FIN";
        case T_IDENT: return "IDENT";
        case T_CONSTANTE: return "CONSTANTE";
        case T_PA: return "PA";
        case T_PC: return "PC";
        case T_COMA: return "COMA";
        case T_PUNTO: return "PUNTO";
        case T_ASIG: return "ASIG";
        case T_MAS: return "MAS";
        case T_MENOS: return "MENOS";
        case T_POR: return "POR";
        case T_DIV: return "DIV";
        case T_MOD: return "MOD";
        case T_MENOR: return "MENOR";
        case T_NUMERAL: return "NUMERAL";
        case T_FDT: return "FDT";
        default: return "DESCONOCIDO";
    }
}


void lista_identificadores(void)
{
    if (token_actual != T_IDENT) {
        error_sintactico(token_actual, "IDENT");
        return;
    }
    printf("   identificador: %s\n", lexema);
    match(T_IDENT);
    while (proximo_token() == T_COMA) {
        match(T_COMA);
        if (token_actual == T_IDENT) {
            printf("   identificador: %s\n", lexema);
            match(T_IDENT);
        } else {
            error_sintactico(token_actual, "IDENT");
            break;
        }
    }
}

void expresion(void)
{
    // expresion := termino { ('+'|'-') termino }
    termino();
    while (proximo_token() == T_MAS || proximo_token() == T_MENOS) {
        Token op = proximo_token();
        match(op);
        termino();
    }
}

void termino(void)
{
    // termino := factor { ('*' | '/' | '%' ) factor }
    factor();
    while (proximo_token() == T_POR || proximo_token() == T_DIV || proximo_token() == T_MOD) {
        Token op = proximo_token();
        match(op);
        factor();
    }
}

void factor(void)
{
    // factor := IDENT | CONSTANTE | '(' expresion ')'
    Token t = proximo_token();
    if (t == T_IDENT) {
        printf("      factor IDENT: %s\n", lexema);
        match(T_IDENT);
    } else if (t == T_CONSTANTE) {
        printf("      factor CONSTANTE: %s\n", lexema);
        match(T_CONSTANTE);
    } else if (t == T_PA) {
        match(T_PA);
        expresion();
        match(T_PC);
    } else {
        error_sintactico(t, "IDENT | CONSTANTE | (");
        // intentar avanzar
        match(t);
    }
}

void sentencia_declaracion(void)
{
    // 'entero' lista_identificadores '#'
    printf("Sentencia: declaracion\n");
    match(T_ENTERO);
    lista_identificadores();
    // asumo que finaliza con '#'
    if (proximo_token() == T_NUMERAL) {
        match(T_NUMERAL);
    } else {
        // permitir no tener # pero advertir
        fprintf(stderr, "Advertencia: declaracion sin '#'. Se esperaba '#'.\n");
    }
}

void lista_expresiones(void)
{
    // lista_expresiones := expresion { ',' expresion }
    expresion();
    while (proximo_token() == T_COMA) {
        match(T_COMA);
        expresion();
    }
}

void sentencia_leer(void)
{
    // leer '(' lista_identificadores ')'
    printf("Sentencia: leer\n");
    match(T_LEER);
    match(T_PA);
    lista_identificadores();
    match(T_PC);
}

void sentencia_escribir(void)
{
    // escribir '(' lista_expresiones ')'
    printf("Sentencia: escribir\n");
    match(T_ESCRIBIR);
    match(T_PA);
    lista_expresiones();
    match(T_PC);
}

void sentencia_asignacion(void)
{
    // IDENT '<-' expresion
    printf("Sentencia: asignacion\n");
    // lexema del IDENT ya está en lexema
    printf("   lhs IDENT: %s\n", lexema);
    match(T_IDENT);
    match(T_ASIG);
    expresion();
}

void parser(void)
{
    printf("Comienzo del parser\n");
    // inicializar token_actual
    debo_escanear = true;
    token_actual = proximo_token();

    // Programeo: 'programa' IDENT '.'
    if (token_actual == T_PROGRAMA) {
        match(T_PROGRAMA);
        if (token_actual == T_IDENT) {
            printf("Programa: %s\n", lexema);
            match(T_IDENT);
        } else {
            error_sintactico(token_actual, "IDENT");
        }
        // opcional: require punto luego del encabezado
        if (proximo_token() == T_PUNTO) {
            match(T_PUNTO);
        } else {
            // no es crítico: advertencia
            fprintf(stderr, "Advertencia: no se encontró '.' luego del encabezado del programa.\n");
        }
    } else {
        fprintf(stderr, "Advertencia: programa no comienza con 'programa'\n");
    }

    // leer sentencias hasta 'fin' o EOF
    while (proximo_token() != T_FIN && proximo_token() != T_FDT) {
        Token inicio = proximo_token();
        if (inicio == T_ENTERO) {
            sentencia_declaracion();
        } else if (inicio == T_LEER) {
            sentencia_leer();
        } else if (inicio == T_ESCRIBIR) {
            sentencia_escribir();
        } else if (inicio == T_IDENT) {
            sentencia_asignacion();
        } else {
            // Token inesperado: mostrar error y consumir para intentar seguir
            error_sintactico(inicio, "inicio de sentencia (entero, leer, escribir, identificador)");
            // consumir el token y continuar
            match(inicio);
        }
    }

    if (proximo_token() == T_FIN) {
        match(T_FIN);
        // opcionalmente, aceptar punto final
        if (proximo_token() == T_PUNTO) {
            match(T_PUNTO);
        }
    } else {
        fprintf(stderr, "Advertencia: fin de programa no encontrado antes de EOF.\n");
    }

    printf("Fin del parser\n");
}
