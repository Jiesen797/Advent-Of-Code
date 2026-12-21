#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <cmath>
using namespace std;

struct Nodo{
    string nombre;
    int id;
};

class HashTable{
    private:
        vector<vector<Nodo> > tabla;
        int n;
        int hash(string nombre);
    public:
        HashTable(int tam);
        int insertar(string nombre);
};

HashTable::HashTable(int tam){
    tabla.resize(tam);
    n = 0;
}

int HashTable::hash(string nombre){
    int h = 0;
    for(size_t i = 0; i < nombre.size(); i++)
        h = (h * 37 + nombre[i]) % tabla.size();
    return h;
}

int HashTable::insertar(string nombre){
    int h = hash(nombre);
    for(size_t i = 0; i < tabla[h].size(); i++)
        if(tabla[h][i].nombre == nombre)
            return tabla[h][i].id;
    tabla[h].push_back({nombre, n});
    n++;
    return n - 1;
}

struct Lugar{
    bool conocido;
    double x, y;
};

struct Instruccion{
    bool medio;
    int destino, a, b;
    int dx, dy;
};

class Mapa{
    private:
        HashTable nombres;
        vector<Lugar> lugares;
        vector<Instruccion> lista;
        int buscar(string nombre);
        void mover(int id, double x, double y);
        double corregir(Instruccion ins);
    public:
        Mapa(string fichero);
        void ajustar();
        void mostrar(string nombre);
};

Mapa::Mapa(string fichero): nombres(769){
    fstream inputf(fichero);
    string linea;
    while(getline(inputf, linea)){
        stringstream ss(linea);
        string nombre, es, tipo, otro, y;
        ss >> nombre >> es >> tipo;
        if(nombre == "")
            continue;
        int id = buscar(nombre);
        int dx = 0, dy = 0;
        if(tipo == "at"){
            ss >> otro;
            sscanf(otro.c_str(), "%d,%d", &dx, &dy);
            lugares[id].x = dx;
            lugares[id].y = dy;
            lugares[id].conocido = true;
        }
        else if(tipo == "between"){
            string otro2;
            ss >> otro >> y >> otro2;
            int a = buscar(otro);
            int b = buscar(otro2);
            lista.push_back({true, id, a, b, 0, 0});
        }
        else{
            sscanf(tipo.c_str(), "%d,%d", &dx, &dy);
            ss >> y >> otro;
            int a = buscar(otro);
            lista.push_back({false, id, a, a, dx, dy});
        }
    }
    inputf.close();
}

int Mapa::buscar(string nombre){
    int id = nombres.insertar(nombre);
    if(id == (int)lugares.size()){
        Lugar nuevo;
        nuevo.conocido = false;
        nuevo.x = 0;
        nuevo.y = 0;
        lugares.push_back(nuevo);
    }
    return id;
}

void Mapa::mover(int id, double x, double y){
    if(!lugares[id].conocido){
        lugares[id].x += x;
        lugares[id].y += y;
    }
}

double Mapa::corregir(Instruccion ins){
    Lugar d = lugares[ins.destino];
    Lugar a = lugares[ins.a];
    Lugar b = lugares[ins.b];
    double ex = (a.x + b.x) / 2 + ins.dx - d.x;
    double ey = (a.y + b.y) / 2 + ins.dy - d.y;
    double pesos = 0;
    if(!d.conocido)
        pesos += 1;
    if(ins.medio){
        if(!a.conocido)
            pesos += 0.25;
        if(!b.conocido)
            pesos += 0.25;
    }
    else if(!a.conocido)
        pesos += 1;
    if(pesos == 0)
        return 0;
    mover(ins.destino, ex / pesos, ey / pesos);
    if(ins.medio){
        mover(ins.a, -ex / 2 / pesos, -ey / 2 / pesos);
        mover(ins.b, -ex / 2 / pesos, -ey / 2 / pesos);
    }
    else
        mover(ins.a, -ex / pesos, -ey / pesos);
    return abs(ex) + abs(ey);
}

void Mapa::ajustar(){
    double error = 1;
    int vueltas = 0;
    while(error > 0.000001 && vueltas < 1000000){
        error = 0;
        for(size_t i = 0; i < lista.size(); i++)
            error += corregir(lista[i]);
        vueltas++;
    }
    cout << "Vueltas: " << vueltas << endl;
}

void Mapa::mostrar(string nombre){
    int id = buscar(nombre);
    cout << nombre << ": " << round(lugares[id].x) << "," << round(lugares[id].y) << endl;
}

int main(int argc, char *argv[]){
    string fichero = "input.txt";
    if(argc > 1)
        fichero = argv[1];
    Mapa mapa(fichero);
    mapa.ajustar();
    mapa.mostrar("X");
    return 0;
}
