DIAS = dia01 dia02 dia03 dia05

all:
	for d in $(DIAS); do g++ -std=c++17 -O2 $$d/main.cpp -o $$d/solucion; done

clean:
	for d in $(DIAS); do rm -f $$d/solucion $$d/solucion.exe; done
