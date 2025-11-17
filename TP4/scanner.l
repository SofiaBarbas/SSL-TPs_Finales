%option noyywrap
%option yylineno

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "parser.y"
#include "y.tab.h"   /* contiene definiciones de tokens y YYSTYPE */

/* yylval proviene del parser (YYSTYPE) */
extern YYSTYPE yylval;

/* contador de errores léxicos (el parser ya declara extern int lex_errors;) */
extern int lex_errors;

/* función auxiliar para duplicar cadena sin usar strdup */
static char *cstrdup(const char *s) {
    if (!s) return NULL;
    size_t n = strlen(s) + 1;
    char *r = (char*)malloc(n);
    if (r) memcpy(r, s, n);
    return r;
}

static void upper_str(char *s) {
    for (; *s; ++s) *s = (char) toupper((unsigned char)*s);
}

%}

/* Reglas de expresiones regulares */
DIGIT       [0-9]
LETRA       [A-Za-z]
IDRE        {LETRA}({LETRA}|[0-9]|_)*
/*IDRE porque es la expresión regular interna usada para reconocer identificadores, no el token ID*/
WS          [ \t\r\n]+

/*---*/

%%

/* espacios (actualiza yylineno automáticamente por %option yylineno) */
{WS}            { /* ignorar espacios y saltos */ }

/* comentarios */
"//".*          { /* comentario hasta fin de línea */ }
"/*"([^*]|\*+[^*/])*\*+ "/"    { /* comentario multilínea - consume */ }

/* asignación: acepta ':=' y también '=' */
":="            { return ASIG; }
"="             { return ASIG; }

/* separadores y símbolos (se retornan como su propio caracter) */
"("             { return '('; }
")"             { return ')'; }
","             { return ','; }
"."             { return '.'; }   
"+"             { return '+'; }
"-"             { return '-'; }
"*"             { return '*'; }
"%"             { return '%'; }

/* constantes enteras (solo enteras no signadas) */
{DIGIT}+        {
                    /* convierte a entero y coloca en yylval */
                    long val = 0;
                    const char *p = yytext;
                    while (*p) { val = val * 10 + (*p - '0'); ++p; }
                    yylval.num = (int) val;
                    return CTE;
                }

/* identificadores y palabras reservadas */
{IDRE}          {
                    /* copia y convierte a minúsculas o mayúsculas para comparar */
                    char tmp[strlen(yytext) + 1];
                    strcpy(tmp, yytext);
                    for (char *q = tmp; *q; ++q) *q = (char) tolower((unsigned char)*q);

                    if (strcmp(tmp, "programa") == 0)  return PROGRAMA;
                    if (strcmp(tmp, "entero") == 0)    return ENTERO;
                    if (strcmp(tmp, "leer") == 0)      return LEER;
                    if (strcmp(tmp, "escribir") == 0)  return ESCRIBIR;
                    if (strcmp(tmp, "fin") == 0)       return FIN;

                    yylval.str = cstrdup(yytext);
                    return ID;
                }

/* cualquier otro caracter no reconocido */
.               {
                    ++lex_errors;
                    fprintf(stderr, "Error léxico en línea %d: carácter inesperado '%s'\n",
                            yylineno, yytext);
                    /* descarta y sigue */
                }

%%



