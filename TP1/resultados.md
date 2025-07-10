TP1 - Resultados de pruebas
Prueba 1: Compilación completa (sin makefile)
Comando ejecutado:

```bash
gcc -std=c18 -Wall -Wextra -pedantic -o prog main.c tabla.c conversion.c
```

respuesta:
Compilación exitosa. Se generó el ejecutable prog.exe.

Comentario:
El proyecto compila correctamente con todos los archivos fuente. No se presentan errores ni advertencias.
---
Prueba 2: Eliminar #include "conversion.h" de tabla.c

Comando ejecutado:
```bash
gcc -std=c18 -Wall -Wextra -pedantic -o prog main.c tabla.c conversion.c
```

Resultado:
```bash
tabla.c: In function ‘armarTabla’:
tabla.c:16:25: error: implicit declaration of function ‘conver’ [-Werror=implicit-function-declaration]
```

Comentario:
El error se debe a que se llama a la función `conver()` sin haber sido declarada previamente, ya que se quitó `conversion.h`. Esto demuestra la necesidad de incluir encabezados para evitar errores de compilación.
---
Prueba 3: Eliminar`#include <stdio.h> de tabla.c

Comando ejecutado:
```bash
gcc -std=c18 -Wall -Wextra -pedantic -o prog main.c tabla.c conversion.c
```

Resultado esperado:
```bash
tabla.c: In function ‘armarTabla’:
tabla.c:12:5: warning: implicit declaration of function ‘printf’
```

Comentario:
`printf` no está declarado porque falta el encabezado `stdio.h`. El compilador lo detecta como un error al estar activado `-Werror`.

---

# Prueba 4: Compilación sin tabla.c

## Comando ejecutado:
```bash
gcc -std=c18 -Wall -Wextra -pedantic -o prog main.c conversion.c
```

## Resultado:
```bash
/usr/bin/ld: /tmp/ccczGvkQ.o: en la función `main':
main.c:(.text+0xb1): undefined reference to `armarTabla'
collect2: error: ld returned 1 exit status
```

## Comentario:
El error es de vinculación. `main.c` depende de la función `armarTabla`, que está definida en `tabla.c`. Al no compilar ese archivo, el enlazador no puede resolver esa referencia.

---
# Prueba 5: Compilación de conversion.c por separado

## Comando ejecutado:
```bash
gcc -std=c18 -Wall -Wextra -pedantic -c conversion.c
```

## Resultado:
```bash
(Sin errores ni advertencias)
```

## Comentario:
La unidad de compilación `conversion.c` se puede compilar sin errores por separado, generando un archivo objeto (`conversion.o`), lo que indica que sus dependencias están bien resueltas.

---
# Prueba 6: Generación del archivo preprocesado conversion.i

## Comando ejecutado:
```bash
gcc -E conversion.c -o conversion.i
```

## Resultado:
Se genera el archivo `conversion.i` con el contenido del archivo `conversion.c` ya preprocesado (resueltos los includes, macros, etc.).

## Comentario:
Este archivo permite ver el código resultante tras la etapa de preprocesamiento, útil para depuración avanzada y análisis del flujo de compilación.
