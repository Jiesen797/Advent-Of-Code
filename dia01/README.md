# Día 1: tabla hash

**Problema.** Multiplicar los tres IDs que más se repiten (parte 1) y los tres que menos (parte 2).

**Técnica.** Tabla hash con encadenamiento. La clave es el ID y se guarda cuántas veces aparece. Después se recorre la tabla tres veces para sacar el mayor (o el menor).


**Uso.** `make` compila, `make test` prueba el ejemplo y `./dia011` y `./dia012` leen `input.txt`.
