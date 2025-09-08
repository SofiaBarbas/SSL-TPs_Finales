#include "scanner.c"

void scanner(void){
    char lexema[100];

    while(){
        
    }

}

char* obtenerLexema(char* lexema){
    char cadena[100]; // Cadena que me ayudara
    char c; // Variable centinela

}

/*

Caracteres especiales a detectar que cortan el lexema
(	)	.	,	<	-	*	"+"	/	%	#	esp	fdt

*/

bool termineDeLeer(char* caracter){
    switch(caracter){
        case '(':
            return false;
        case ')':
            return false;
        case '.':
            return false;
        case ',':
            return false;
        case '<':
            return false;
        case '-':
            return false;
        case '*':
            return false;
        case '+':
            return false;
        case '/':
            return false;
        case '#':
            return false;
        case ' ':
            return false;
        default:
            return true;
    }
}

char* clasificarCaracterEspecial(char* c){
        switch(c){
        case '(':
            printf("Paréntesis que abre '%c'\n", c);
            break;
        case ')':
            printf("Paréntesis que cierra '%c'\n", c);
            break;
        case '.':
            printf("Punto '%c'\n", c);
            break;
        case ',':
            printf("Coma '%c'\n", c);
            break;
        case '<':
            printf("Error en asignación solo vino '%c'\n", c);
            break;
        case '-':
            printf("Menos '%c'\n", c);
            break;
        case '*':
            printf("Multiplicación '%c'\n", c);
            break;
        case '+':
            printf("Más '%c'\n", c);
            break;
        case '/':
            printf("Paréntesis que abre '%c'\n", c);
            break;
        case '#':
            printf("Paréntesis que abre '%c'\n", c);
            break;
        default:
            return true;
    }
}

void clasificarIdentficador(char* lexema){
    if(esIdentficador(lexema)){
        printf("Identficador '%s'\n", lexema);
    }
    if(esContante(lexema)){
        printf("Constante '%s'\n", lexema);
    }
}

bool esIdentificador(char* lexema){
    if (cadena[0] == '\0' || !isalpha(cadena[0])) {
        return false;
    }
    for (int i = 1; cadena[i] != '\0'; i++) {
        if (!isalnum(cadena[i])) {
            return false;
        }
    }
    for (int i = 1; cadena[i] != '\0'; i++) {
        if (!isalnum(cadena[i])) {
            return false;
        }
    }
    return true;
}

bool esConstante(const char* cadena) {
    for (int i = 0; cadena[i] != '\0'; i++) {
        if (!isdigit(cadena[i])) {
            return false; 
        }
    }
    return true;
}

void errorGeneral(char* lexema){
    printf("Error general '%s'\n", lexema);

}

void errorDeAsignacion(char* lexema){
    printf("Error en asignación '%s'\n", lexema);
}

