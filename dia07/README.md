# Día 7: tabla hash, grafo y recorrido en anchura

**Problema.** Calcular las coordenadas de SHOVEL (parte 1) y de X (parte 2).

**Técnica.** La tabla hash convierte cada nombre en un número. En la parte 1 los lugares son vértices y las instrucciones los unen: se empieza por los que tienen coordenadas y se deducen los vecinos con una cola. En la parte 2 hay lugares que dependen unos de otros a la vez, así que se corrigen poco a poco todas las posiciones hasta que se cumplen todas las instrucciones (método iterativo).

**Uso.** `make` compila, `make test` prueba el ejemplo y `./dia071` y `./dia072` leen `input.txt`.
