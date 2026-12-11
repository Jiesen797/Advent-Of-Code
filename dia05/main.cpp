#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int MAX = 100000;

char tabla[MAX];

bool sirve(string codigo, int p) {
    for (int i = 0; i < p; i++) {
        tabla[i] = '?';
    }

    for (int i = 0; i < codigo.length(); i++) {
        char c = codigo[i];
        if (c == '?') {
            continue;
        }

        int pos = i % p;
        if (tabla[pos] == '?') {
            tabla[pos] = c;
        } else if (tabla[pos] != c) {
            return false;
        }
    }
    return true;
}

int main() {
    ifstream fichero("input.txt");
    if (!fichero) {
        cout << "No se pudo abrir el fichero" << endl;
        return 1;
    }

    long long total = 0;
    string codigo;

    while (getline(fichero, codigo)) {
        if (codigo.length() == 0) {
            continue;
        }

        int p = 1;
        while (!sirve(codigo, p)) {
            p++;
        }

        total = total + p;
    }
    fichero.close();

    cout << "Total de instrucciones: " << total << endl;
    return 0;
}
