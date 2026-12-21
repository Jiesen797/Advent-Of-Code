#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <queue>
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
    int x, y;
    vector<int> instrucciones;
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
        queue<int> cola;
        void anotar(Instruccion ins);
        void fijar(int id, int x, int y);
        void aplicar(Instruccion ins);
    public:
        Mapa(string fichero);
        void recorrer();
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
            fijar(id, dx, dy);
        }
        else if(tipo == "between"){
            string otro2;
            ss >> otro >> y >> otro2;
            int a = buscar(otro);
            int b = buscar(otro2);
            anotar({true, id, a, b, 0, 0});
        }
        else{
            sscanf(tipo.c_str(), "%d,%d", &dx, &dy);
            ss >> y >> otro;
            int a = buscar(otro);
            anotar({false, id, a, a, dx, dy});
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

void Mapa::anotar(Instruccion ins){
    int num = lista.size();
    lista.push_back(ins);
    lugares[ins.destino].instrucciones.push_back(num);
    lugares[ins.a].instrucciones.push_back(num);
    if(ins.medio)
        lugares[ins.b].instrucciones.push_back(num);
}

void Mapa::fijar(int id, int x, int y){
    if(lugares[id].conocido)
        return;
    lugares[id].conocido = true;
    lugares[id].x = x;
    lugares[id].y = y;
    cola.push(id);
}

void Mapa::aplicar(Instruccion ins){
    Lugar d = lugares[ins.destino];
    Lugar a = lugares[ins.a];
    Lugar b = lugares[ins.b];
    if(ins.medio){
        if(a.conocido && b.conocido)
            fijar(ins.destino, (a.x + b.x) / 2, (a.y + b.y) / 2);
        else if(d.conocido && a.conocido)
            fijar(ins.b, 2 * d.x - a.x, 2 * d.y - a.y);
        else if(d.conocido && b.conocido)
            fijar(ins.a, 2 * d.x - b.x, 2 * d.y - b.y);
    }
    else{
        if(a.conocido)
            fijar(ins.destino, a.x + ins.dx, a.y + ins.dy);
        else if(d.conocido)
            fijar(ins.a, d.x - ins.dx, d.y - ins.dy);
    }
}

void Mapa::recorrer(){
    while(!cola.empty()){
        int id = cola.front();
        cola.pop();
        for(size_t i = 0; i < lugares[id].instrucciones.size(); i++)
            aplicar(lista[lugares[id].instrucciones[i]]);
    }
}

void Mapa::mostrar(string nombre){
    int id = buscar(nombre);
    if(lugares[id].conocido)
        cout << nombre << ": " << lugares[id].x << "," << lugares[id].y << endl;
    else
        cout << nombre << ": no se puede calcular" << endl;
}

int main(int argc, char *argv[]){
    string fichero = "input.txt";
    if(argc > 1)
        fichero = argv[1];
    Mapa mapa(fichero);
    mapa.recorrer();
    mapa.mostrar("SHOVEL");
    return 0;
}
