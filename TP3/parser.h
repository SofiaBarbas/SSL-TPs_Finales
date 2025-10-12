#ifndef PARSER_H
#define PARSER_H

#include <stdbool.h>
#include <stdio.h>
#include "scanner.h"


void parser(void);
void programa(void);
void listaSentencias(void);
void sentencia(void);
void listaIdentificadores(void);
void listaExpresiones(void);
void expresion(void);
void termino(void);
void primaria(void);

#endif