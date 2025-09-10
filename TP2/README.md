# TP2 - Escáner

**Universidad Tecnológica Nacional**  
**Facultad Regional Buenos Aires**  
**Sintaxis y Semántica de los Lenguajes K2053**

## Descripción
- En nuestra tabla de transicion los estados 2  y 4  son aceptores, pero antes de devolver el token validamos: si el lexema empieza con ‘<’ y no forma “<-”, se informa *ERROR ASIGNACION*; las secuencias de símbolos inválidos se agrupan en 17 y se cierran en 18, devolviendo un único *ERROR COMUN*y para el *ERROR DE CONSTANTE* la TT cuando esta en el estado 3 debe ir al estado 17 donde se encuentra el error léxico segun la descripción de nuestro lenguaje mini. 

## Archivos del proyecto

- `main.c` - Inicio del programa
- `Tabla TP 2.xlxs` - Documentación de la tabla de transición
- `scanner.c`  - Reconocedor léxico
- `scanner.h`  - Interfaz del anterior
- `makefile` - Automatización de la compilación

# Grupo 10 - K2053
* Integrantes: 
  - Barbás, Sofía
  - Escobar, Karlene
  - Maccio, Santino Nazareno
  - Maresco, Luciano Gaston
  - Patiño Parra, Julio Enrique
  - Sanchez Siñani, Gustavo Daniel
  - Siclari Santiago, Nicolas
  - Vidal Gamonal, Axel Ruben
