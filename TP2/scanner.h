#ifndef SCANNER_H
#define SCANNER_H
#include <stdio.h>

//Como no hay comentarios, no tengo en cuenta el #
//palabra reserva = identificador
typedef enum {
    // Tokens
    TOK_IDENT = 256, // identificadores
    TOK_CONST, // constantes numéricas
    TOK_ASIG,     // "<-"
    TOK_MAS,      // +
    TOK_MENOS,    // -
    TOK_MULT,     // *
    TOK_DIV,      // /
    TOK_MOD,      // %
    TOK_LPAREN,   // (
    TOK_RPAREN,   // )
    TOK_COMA,     // ,
    TOK_PUNTO,    // .

    // Errores
    TOK_ERR_GENERAL, //Error común, Error de identificador, Error de constante
    TOK_ERR_ASIG, // Se leyó < pero luego no vino -

    TOK_FDT // Fin de texto
} Token;

typedef struct {
    Token token;
    char lexema[256];
} Lexema;

void scanner_init(FILE *in);
Lexema scanner_next(void);

#endif