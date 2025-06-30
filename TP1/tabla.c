#include <stdio.h>
#include <assert.h>
#include "tabla.h"
#include "conversion.h"

void armarTabla(float valorIni, float valorFin, float incremento){
    float valorI = valorIni;
    float valorF = valorFin;

    //VALIDO VALORES
    assert(incremento > 0);
    assert(valorI <= valorF);
    //ARMO ENCABEZADO
    printf("|  psi  |   kPa   |\n");
    printf("|-------|---------|\n");
    //VOY DEL VALOR INICIAL AL FINAL Y CONVIERTO A MEDIDA QUE LEO
    for(valorI; valorI <= valorF; valorI+=incremento){
        float valorIDOS = conver(valorI);
        printf("| %5.2f | %7.2f |\n", valorI, valorIDOS);
    }

    /* printf("| %4s | %7s |\n", "psi ", "kpa");
    printf("| %4s | %7s |\n", valorI, valorIDOS);
    if(increCantidad == 0){
        float incremento = 1;
        while(valorI < valorF){
            valorI = valorI + incremento;
            valorIDOS = conver(valorI);
            printf("| %4s | %7s |\n", valorI, valorIDOS);
        }
    } else {
        int i = 0;
        int tam = sizeof(incre) / sizeof(incre[0]);
        while(valorI < valorF){
            if(i<=tam){
            float incremento = incre[i];
            valorI = valorI + incremento;
            valorIDOS = conver(valorI);
            printf("| %4s | %7s |\n", valorI, valorIDOS);
            i = i + 1;
            } else {
            valorI = valorI + incre[i];
            valorIDOS = conver(valorI);
            printf("| %4s | %7s |\n", valorI, valorIDOS);
            }
        }
    } */
}
