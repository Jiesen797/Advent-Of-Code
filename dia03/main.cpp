#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int MAX = 1000;

string mapa[MAX];
bool filas[MAX];

int main() {
    ifstream fichero("input.txt");
    if (!fichero) {
        cout << "No se pudo abrir el fichero" << endl;
        return 1;
    }

    int alto = 0;
    string linea;
    while (getline(fichero, linea)) {
        if (linea.length() > 0) {
            mapa[alto] = linea;
            alto++;
        }
    }
    fichero.close();

    int ancho = mapa[0].length();
    long long total = 0;

    for (int c1 = 0; c1 < ancho; c1++) {
        for (int c2 = c1 + 1; c2 < ancho; c2++) {
            int d = c2 - c1;

            for (int f = 0; f < alto; f++) {
                if (mapa[f][c1] == '#' && mapa[f][c2] == '#') {
                    filas[f] = true;
                } else {
                    filas[f] = false;
                }
            }

            for (int f = 0; f + d < alto; f++) {
                if (filas[f] && filas[f + d]) {
                    total++;
                }
            }
        }
    }

    cout << "Cuadrados: " << total << endl;
    return 0;
}
