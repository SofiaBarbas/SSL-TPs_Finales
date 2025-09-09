#include <stdio.h>
#include <stdlib.h>
#include "scannerV2.c"

int main(int argc, char *argv[]) {

    
    int token;
    while ((token = scanner(stdin)) != FDT) {
    }
    return 0;

}
