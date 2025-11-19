%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"

void yyerror(const char *s);
extern YYSTYPE yylval; 

int lex_errors = 0;
char buffer_err[256];
%}

%option outfile="scanner.c"
%option header-file="scanner.h"
%option yylineno
%option noyywrap
%option noinput
%option nounput

letra           [a-zA-Z]
digito          [0-9]
id              {letra}({letra}|{digito})*
cte             {digito}+
comentario      "#"([^\n])*
invalido        [^a-zA-Z0-9\+\-\*\/%\(\),\.<=\t\n\r\# ]

%%
"programa"      { return PROGRAMA; }
"entero"        { return ENTERO; }
"leer"          { return LEER; }
"escribir"      { return ESCRIBIR; }
"fin"           { return FIN; }

{id}            { yylval.str = strdup(yytext); return ID; }
{cte}           { yylval.num = atoi(yytext); return CTE; }

"<-"            { return ASIG; }
"<"             { sprintf(buffer_err, "línea #%d: Error léxico: asignación mal formada: %s", yylineno, yytext); fprintf(stdout, "%s\n", buffer_err); lex_errors++; }
"+"             { return '+'; }
"-"             { return '-'; }
"*"             { return '*'; }
"%"             { return '%'; }
"/"             { return '/'; }
"("             { return '('; }
")"             { return ')'; }
","             { return ','; }
"."             { return '.'; }

{comentario}    { }
[ \t\r\n]+      { }

{cte}{letra}+({letra}|{digito})* {
    sprintf(buffer_err, "línea #%d: Error léxico: constante inválida: %s", yylineno, yytext);
    fprintf(stdout, "%s\n", buffer_err);
    lex_errors++;
}

{id}{invalido}+({letra}|{digito}|{invalido})* {
    sprintf(buffer_err, "línea #%d: Error léxico: identificador inválido: %s", yylineno, yytext);
    fprintf(stdout, "%s\n", buffer_err);
    lex_errors++;
}

{invalido}+ {
    sprintf(buffer_err, "línea #%d: Error léxico: cadena desconocida: %s", yylineno, yytext);
    fprintf(stdout, "%s\n", buffer_err);
    lex_errors++;
}

%%


