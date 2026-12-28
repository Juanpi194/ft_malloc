TODO: Do the Makefile

TODO: Debug Mode

TODO: Tests

## DIVISIÓN DE CARPETAS

### HEADERS

En una carpeta inc.
Dentro de inc, el único header público es ft_malloc.h, el resto estarán en la carpeta internal, y no serán públicos.

### SOURCE

En la carpeta src, los archivos con las funciones públicas, y el resto de carpetas.

- blocks: Inicialización de bloques, búsqueda de bloques

- core: Utilidad compartida por las funciones públicas

- utils: Utilidad compartida por cualquier función de src

- zones: Creación de zonas, búsqueda de zonas
