# TP2 - Escáner con Tabla de Transición

**Universidad Tecnológica Nacional**  
**Facultad Regional Buenos Aires**  
**Sintaxis y Semántica de los Lenguajes K2053**

## Descripción

Programa que implementa un **escáner léxico** para el lenguaje **mini**, construido a partir de una **Tabla de Transición (TT)**.  
El escáner **lee desde `stdin`** y emite, por **`stdout`**, la secuencia de **tokens** reconocidos hasta **FDT**.  
Incluye manejo de **errores léxicos** (por ejemplo, *error general* y *error de asignación* cuando `<` no es seguido por `-`).  
Las **palabras reservadas** del mini se tratan como **identificadores**, según lo indicado por la cátedra.

**Modo de uso (ejemplo):**
```bash
gcc -std=c11 -Wall -Wextra -pedantic -o tp2 main.c scanner.c
./tp2 < tests/entrada.txt
```

## Integrantes

- BARBÁS, SOFÍA
- ESCOBAR, KARLENE
- MACCIO, SANTINO NAZARENO
- MARESCO, LUCIANO GASTON
- PATIÑO PARRA, JULIO ENRIQUE
- SANCHEZ SIÑANI, GUSTAVO DANIEL
- SICLARI SANTIAGO, NICOLAS
- VIDAL GAMONAL, AXEL RUBEN

## Archivos del proyecto

- `main.c` — Punto de entrada: invoca al escáner hasta **FDT** e imprime **nombre de token** (y lexema si corresponde).
- `scanner.c` / `scanner.h` — Implementación y API del escáner (TT, mapeo carácter→columna, motor, tipos de token, errores).
- `Tabla.md` *(o `Tabla.csv`)* — **Documento de la Tabla de Transición**: clases de caracteres (columnas), estados (filas), estados de aceptación y errores.
- `docs/BNFmini.pdf` — Gramática de referencia del lenguaje **mini**.
- `docs/LenguajeMini.pdf` — Descripción del **mini** y tokens.
- `tests/entrada.txt` — Entrada de prueba.
- `tests/salida.txt` — Salida esperada (oráculo).
- `Makefile` — Automatiza la compilación.
- `run_test.sh` — Compila y ejecuta contra `tests/entrada.txt`, generando `tests/salida_actual.txt` y mostrando `diff`.

## Especificaciones técnicas

- **Compilador:** GCC
- **Estándar C:** C11
- **Flags:** `-std=c11 -Wall -Wextra -pedantic`
- **Executable:** `tp2`
