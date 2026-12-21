#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>
using namespace std;

int dr[4] = {-1, 0, 1, 0};
int dc[4] = {0, -1, 0, 1};

struct Celda{
    int fila, col;
};

struct Estado{
    vector<Celda> robots;
    int pasos;
    int total;
    bool operator <(const Estado &e) const{
        return total > e.total;
    }
};

class ABB{
    private:
        struct nodo{
            string clave;
            nodo *izq;
            nodo *der;
        };
        nodo *raiz;
        bool insertar(nodo *&n, string &clave);
        void borrar(nodo *n);
    public:
        ABB();
        ~ABB();
        bool insertar(string clave);
};

ABB::ABB(){
    raiz = NULL;
}

ABB::~ABB(){
    borrar(raiz);
}

void ABB::borrar(nodo *n){
    if(n != NULL){
        borrar(n->izq);
        borrar(n->der);
        delete n;
    }
}

bool ABB::insertar(string clave){
    return insertar(raiz, clave);
}

bool ABB::insertar(nodo *&n, string &clave){
    if(n == NULL){
        n = new nodo;
        n->clave = clave;
        n->izq = NULL;
        n->der = NULL;
        return true;
    }
    if(clave < n->clave)
        return insertar(n->izq, clave);
    if(clave > n->clave)
        return insertar(n->der, clave);
    return false;
}

class Region{
    private:
        vector<string> mapa;
        vector<Celda> robots;
        vector<vector<int> > dist;
        void calcular_distancias();
        int lejano(vector<Celda> pos);
        string clave(vector<Celda> pos);
        bool todos_a_salvo(vector<Celda> pos);
        bool puede(vector<Celda> &pos, int robot, int dir);
        vector<Celda> mover(vector<Celda> pos, int dir);
    public:
        Region(vector<string> mapa);
        int resolver();
};

Region::Region(vector<string> mapa){
    this->mapa = mapa;
    for(size_t i = 0; i < mapa.size(); i++)
        for(size_t j = 0; j < mapa[i].size(); j++)
            if(mapa[i][j] == '@')
                robots.push_back({(int)i, (int)j});
}

void Region::calcular_distancias(){
    queue<Celda> cola;
    dist.resize(mapa.size(), vector<int>(mapa[0].size(), -1));
    for(size_t i = 0; i < mapa.size(); i++)
        for(size_t j = 0; j < mapa[i].size(); j++)
            if(mapa[i][j] == 'S'){
                dist[i][j] = 0;
                cola.push({(int)i, (int)j});
            }
    while(!cola.empty()){
        Celda c = cola.front();
        cola.pop();
        for(int i = 0; i < 4; i++){
            int f = c.fila + dr[i];
            int k = c.col + dc[i];
            if(mapa[f][k] != '#' && dist[f][k] == -1){
                dist[f][k] = dist[c.fila][c.col] + 1;
                cola.push({f, k});
            }
        }
    }
}

int Region::lejano(vector<Celda> pos){
    int mayor = 0;
    for(size_t i = 0; i < pos.size(); i++)
        if(dist[pos[i].fila][pos[i].col] > mayor)
            mayor = dist[pos[i].fila][pos[i].col];
    return mayor;
}

string Region::clave(vector<Celda> pos){
    string res = "";
    for(size_t i = 0; i < pos.size(); i++){
        res += (char)pos[i].fila;
        res += (char)pos[i].col;
    }
    return res;
}

bool Region::todos_a_salvo(vector<Celda> pos){
    for(size_t i = 0; i < pos.size(); i++)
        if(mapa[pos[i].fila][pos[i].col] != 'S')
            return false;
    return true;
}

bool Region::puede(vector<Celda> &pos, int robot, int dir){
    int f = pos[robot].fila + dr[dir];
    int c = pos[robot].col + dc[dir];
    if(mapa[f][c] == '#')
        return false;
    for(size_t i = 0; i < pos.size(); i++)
        if(pos[i].fila == f && pos[i].col == c)
            return puede(pos, i, dir);
    return true;
}

vector<Celda> Region::mover(vector<Celda> pos, int dir){
    vector<Celda> res = pos;
    for(size_t i = 0; i < pos.size(); i++)
        if(puede(pos, i, dir)){
            res[i].fila += dr[dir];
            res[i].col += dc[dir];
        }
    return res;
}

int Region::resolver(){
    ABB visitados;
    priority_queue<Estado> cola;
    calcular_distancias();
    cola.push({robots, 0, lejano(robots)});
    while(!cola.empty()){
        Estado actual = cola.top();
        cola.pop();
        if(todos_a_salvo(actual.robots))
            return actual.pasos;
        if(visitados.insertar(clave(actual.robots))){
            for(int i = 0; i < 4; i++){
                vector<Celda> nuevo = mover(actual.robots, i);
                int pasos = actual.pasos + 1;
                cola.push({nuevo, pasos, pasos + lejano(nuevo)});
            }
        }
    }
    return -1;
}

int main(int argc, char *argv[]){
    string fichero = "input.txt";
    if(argc > 1)
        fichero = argv[1];
    fstream inputf(fichero);
    string linea;
    vector<string> mapa;
    long long producto = 1;
    bool quedan = true;
    while(quedan){
        quedan = (bool)getline(inputf, linea);
        if(quedan && linea != "")
            mapa.push_back(linea);
        else if(mapa.size() > 0){
            Region region(mapa);
            int minimo = region.resolver();
            cout << "Region: " << minimo << endl;
            producto *= minimo;
            mapa.clear();
        }
    }
    inputf.close();
    cout << "Producto: " << producto << endl;
    return 0;
}
