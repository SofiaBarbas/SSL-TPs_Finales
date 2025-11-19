#include <stdio.h>
#include <stdlib.h>

extern int yyparse(void);
extern int lex_errors;
extern int syn_errors;

int main(void) {

    yyparse();

    //el archivo del enunciado incluye un error ortografico en el primer "Errores", pero lo conservamos para ajustarnos al enunciado

    if (syn_errors + lex_errors == 0) {
        printf("Compilación terminada con éxito\n");
        printf("Errors sintácticos: %d - Errores léxicos: %d\n", syn_errors, lex_errors);
        return 0;
    } else {
        printf("Errores de compilación\n");
        printf("Errors sintácticos: %d - Errores léxicos: %d\n", syn_errors, lex_errors);
        return 1;
    }
}

