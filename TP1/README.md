# TP1 - Conversión de presiones

**Universidad Tecnológica Nacional**  
**Facultad Regional Buenos Aires**  
**Sintaxis y Semántica de los Lenguajes K2053**

## Descripción

Programa que genera una tabla de conversión de presiones entre psi (libras por pulgada cuadrada) y kPa (kilopascales). Los valores a convertir se especifican mediante parámetros al ejecutar el programa.

**Factor de conversión:** 1 psi = 6.8947572932 kPa

## Integrantes

- BARBÁS, SOFÍA
- ESCOBAR FIGUERA, KARLENE ISABEL DEL VALLE
- MACCIO, SANTINO NAZARENO
- MARESCO, LUCIANO GASTON
- PATIÑO PARRA, JULIO ENRIQUE
- SANCHEZ SIÑANI, GUSTAVO DANIEL
- SICLARI SANTIAGO, NICOLAS
- VIDAL GAMONAL, AXEL RUBEN

## Archivos del proyecto

- `main.c` - Punto de entrada, validación de parámetros
- `tabla.c` / `tabla.h` - Generación y visualización de la tabla
- `conversion.c` / `conversion.h` - Funciones de conversión psi ↔ kPa
- `makefile` - Automatización de la compilación
- `conversion.i` - Archivo preprocesado de conversion.c

## Especificaciones técnicas

- **Compilador:** GCC
- **Estándar C:** C18
- **Flags:** `-std=c18 -Wall -Wextra -pedantic`
- **Executable:** `prog.exe`