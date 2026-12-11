#include <iostream>
#include <fstream>
using namespace std;

const int TAM = 10007;

int claves[TAM];
int veces[TAM];
bool ocupado[TAM];

int funcionHash(int id) {
    if (id < 0) id = -id;
    return id % TAM;
}

void insertar(int id) {
    int pos = funcionHash(id);

    while (ocupado[pos] && claves[pos] != id) {
        pos = (pos + 1) % TAM;
    }

    if (ocupado[pos]) {
        veces[pos] = veces[pos] + 1;
    } else {
        ocupado[pos] = true;
        claves[pos] = id;
        veces[pos] = 1;
    }
}

int main() {
    for (int i = 0; i < TAM; i++) {
        ocupado[i] = false;
        veces[i] = 0;
    }

    ifstream fichero("input.txt");
    if (!fichero) {
        cout << "No se pudo abrir el fichero" << endl;
        return 1;
    }

    int id;
    while (fichero >> id) {
        insertar(id);
    }
    fichero.close();

    long long resultado = 1;
    for (int i = 0; i < 3; i++) {
        int max_pos = -1;
        int max_veces = 0;

        for (int j = 0; j < TAM; j++) {
            if (ocupado[j] && veces[j] > max_veces) {
                max_veces = veces[j];
                max_pos = j;
            }
        }

        cout << "ID " << claves[max_pos] << " aparece " << max_veces << " veces" << endl;
        resultado = resultado * claves[max_pos];
        veces[max_pos] = 0;
    }

    cout << "Resultado: " << resultado << endl;
    return 0;
}
