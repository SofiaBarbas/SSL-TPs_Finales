#include <stdio.h>
#include <stdlib.h>

extern int yyparse(void);
extern int lex_errors;
extern int syn_errors;

int main(void) {

    yyparse();

    printf("Errores lexicos: %d\n", lex_errors);
    printf("Errores sintacticos: %d\n", syn_errors);

    return 0;
}
