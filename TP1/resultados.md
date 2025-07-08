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
