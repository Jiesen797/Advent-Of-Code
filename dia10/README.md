# Día 10: caminos mínimos, programación dinámica y árbol binario de búsqueda

**Problema.** Llevar todos los robots a los refugios con el mínimo de instrucciones, moviéndolos por separado (parte 1) o todos a la vez (parte 2).

**Técnica.** Parte 1: recorrido en anchura desde cada robot, y programación dinámica con memoización para repartir los refugios. Parte 2: cada estado son las posiciones de todos los robots. Se usa una cola de prioridad que saca primero el estado con menor pasos + distancia del robot más lejano a un refugio (A*), y un árbol binario de búsqueda (ABB) para los estados visitados.

**Uso.** `make` compila, `make test` prueba el ejemplo y `./dia101` y `./dia102` leen `input.txt`.
