#include <stdio.h>
#include <stdlib.h>

/* Declarados por flex y bison */
extern int yyparse(void);
extern int lex_errors;
extern int syn_errors;
extern FILE *yyin;


int main(int argc, char *argv[]) {
  
    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) {
            perror("No se pudo abrir el archivo de entrada");
            return EXIT_FAILURE;
        }
    } else {
        yyin = stdin;
    }

    int parse_result = yyparse();

    printf("\n---- Resumen ----\n");
    printf("Errores léxicos   : %d\n", lex_errors);
    printf("Errores sintácticos: %d\n", syn_errors);

    if (parse_result == 0 && lex_errors == 0 && syn_errors == 0) {
        printf("Análisis finalizado SIN errores.\n");
    } else {
        printf("Análisis finalizado CON errores.\n");
    }

    if (yyin != stdin) {
        fclose(yyin);
    }

    return (parse_result == 0 && lex_errors == 0 && syn_errors == 0)
           ? EXIT_SUCCESS
           : EXIT_FAILURE;
}
