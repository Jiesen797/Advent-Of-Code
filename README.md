Día 1

Contamos cuántas veces aparece cada ID utilizando una tabla hash.

Después buscamos los 3 IDs que más se repiten y los multiplicamos. Cada vez que encontramos uno, lo quitamos para no volver a elegirlo.

Día 2

Guardamos la posición de cada color en una tabla.

Cuando el robot recibe un color, calculamos cuántos pasos tiene que avanzar para llegar a él. Si el color es el mismo en el que está, da una vuelta completa.

Día 3

Buscamos parejas de columnas que tengan árboles en las mismas filas.

Después comprobamos si hay árboles también en otras dos filas que formen un cuadrado. Si se cumple, contamos ese cuadrado.

Día 5

Probamos diferentes números de instrucciones, empezando por 1.

Comprobamos si cada instrucción puede imprimir siempre el mismo color. Los signos ? no cuentan.

Cuando encontramos un número que funciona, lo sumamos al resultado y pasamos al siguiente código.

Cómo ejecutar los programas

Para ejecutar los programas necesitamos tener instalado un compilador de C++, como g++.

Cada programa lee los datos de un archivo llamado input.txt, que debe estar dentro de su carpeta.

Por ejemplo, para ejecutar el día 1:

cd dia01
g++ -std=c++17 -O2 main.cpp -o solucion
./solucion

En Windows se ejecuta con:

solucion.exe

También podemos compilar todos los ejercicios desde la carpeta principal utilizando:

make
