#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int tabla[256];

int main() {
    for (int i = 0; i < 256; i++) {
        tabla[i] = -1;
    }

    tabla['r'] = 0;
    tabla['o'] = 1;
    tabla['y'] = 2;
    tabla['g'] = 3;
    tabla['b'] = 4;
    tabla['v'] = 5;

    ifstream fichero("input.txt");
    if (!fichero) {
        cout << "No se pudo abrir el fichero" << endl;
        return 1;
    }

    string programa;
    fichero >> programa;
    fichero.close();

    int actual = 0;
    long long total = 0;

    for (int i = 0; i < programa.length(); i++) {
        int destino = tabla[programa[i]];
        if (destino == -1) {
            continue;
        }

        int distancia = (destino - actual + 5) % 6 + 1;
        total = total + distancia;
        actual = destino;
    }

    cout << "Distancia total: " << total << endl;
    return 0;
}
