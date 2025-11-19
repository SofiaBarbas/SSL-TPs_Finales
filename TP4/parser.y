%{
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include "scanner.h"

    int yylex(void);
    void yyerror(const char *s);

    extern int lex_errors;
    int syn_errors = 0;
%}
/* para msj de errores */
%define parse.error verbose

/* directivas para los nombres de archivo de salida segun punto h del enunciado*/
%output "parser.c"
%defines "parser.h"

/* tipos de val */
%union {
    char* str;
    int   num;
}

/* token */
%token PROGRAMA ENTERO LEER ESCRIBIR FIN
%token <str> ID
%token <num> CTE
%token ASIG
/* operadores */
%left '+' '-'
%left '*' '%'
%right UMINUS

%%

/* gramatica */
input
    : programa
    ;

programa
    : PROGRAMA ID
      {
        printf("programa: %s\n", $2);
        if ($2) free($2);
      }
      lista_sentencias FIN
    ;

lista_sentencias
    :
    | lista_sentencias sentencia
    ;

sentencia
    : declaracion '.'
    | lectura '.'
    | asignacion '.'
    | escritura '.'
    | error '.'            { yyerrok; }
    | ID '.'               { /* sentencia inválida */ }
    ;

declaracion
    : ENTERO ID
      {
        printf("Sentencia declaración: %s\n", $2);
        if ($2) free($2);
      }
    ;

lectura
    : LEER '(' lista_ids ')'
      {
        printf("Sentencia leer\n");
      }
    ;

lista_ids
    : ID              { if ($1) free($1); }
    | lista_ids ',' ID { if ($3) free($3); }
    ;

asignacion
    : ID ASIG expr
      {
        printf("Sentencia asignación\n");
        if ($1) free($1);
      }
    ;

escritura
    : ESCRIBIR '(' lista_expr ')'
      {
        printf("Sentencia escribir\n");
      }
    ;

lista_expr
    : expr
    | lista_expr ',' expr
    ;


expr
    : expr '+' expr       { printf("suma\n"); }
    | expr '*' expr       { printf("multiplicación\n"); }
    | expr '%' expr       { printf("módulo\n"); }
    | '-' expr %prec UMINUS { printf("inversión\n"); }

    | '(' { printf("abre paréntesis\n"); } expr ')' { printf("cierra paréntesis\n"); }
    | ID                  { if ($1) free($1); }
    | CTE
    ;

%%

void yyerror(const char *s) {
  /* cuenta y devuelve cantidad de errores */
  syn_errors++;
  /* mostrar el mensaje de error con numero de linea como en salidaerr.txt */
  fprintf(stdout, "línea #%d: %s\n", yylineno, s);
}