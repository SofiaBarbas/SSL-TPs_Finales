#include <stdio.h>
#include <assert.h>
#include "tabla.h"
#include "conversion.h"

void armarTabla(float valorInicial, float valorFinal, float incremento){
    float valorI = valorInicial;
    float valorIDOS;

    assert(incremento > 0);
    assert(valorI <= valorFinal);
    
    printf("|  psi |   kPa   |\n");
    printf("|------|---------|\n");

    for(; valorI <= valorFinal; valorI += incremento){
        valorIDOS = conver(valorI);
        printf("| %.1f | %.3f |\n", valorI, valorIDOS);
    }
}
