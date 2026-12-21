#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>
using namespace std;

#define INFINITO 1000000

int dr[4] = {-1, 0, 1, 0};
int dc[4] = {0, -1, 0, 1};

struct Celda{
    int fila, col;
};

class Region{
    private:
        vector<string> mapa;
        vector<Celda> robots;
        vector<Celda> refugios;
        vector<vector<int> > dist;
        vector<vector<int> > memo;
        vector<int> distancias(Celda origen);
        int asignar(int robot, int usados);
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
            else if(mapa[i][j] == 'S')
                refugios.push_back({(int)i, (int)j});
}

vector<int> Region::distancias(Celda origen){
    vector<vector<int> > d(mapa.size(), vector<int>(mapa[0].size(), -1));
    queue<Celda> cola;
    d[origen.fila][origen.col] = 0;
    cola.push(origen);
    while(!cola.empty()){
        Celda c = cola.front();
        cola.pop();
        for(int i = 0; i < 4; i++){
            int f = c.fila + dr[i];
            int k = c.col + dc[i];
            if(mapa[f][k] != '#' && d[f][k] == -1){
                d[f][k] = d[c.fila][c.col] + 1;
                cola.push({f, k});
            }
        }
    }
    vector<int> res;
    for(size_t i = 0; i < refugios.size(); i++){
        int valor = d[refugios[i].fila][refugios[i].col];
        if(valor == -1)
            valor = INFINITO;
        res.push_back(valor);
    }
    return res;
}

int Region::asignar(int robot, int usados){
    if(robot == (int)robots.size())
        return 0;
    if(memo[robot][usados] != -1)
        return memo[robot][usados];
    int mejor = INFINITO;
    for(size_t i = 0; i < refugios.size(); i++){
        int bit = 1 << i;
        if((usados & bit) == 0){
            int coste = dist[robot][i] + asignar(robot + 1, usados + bit);
            if(coste < mejor)
                mejor = coste;
        }
    }
    memo[robot][usados] = mejor;
    return mejor;
}

int Region::resolver(){
    for(size_t i = 0; i < robots.size(); i++)
        dist.push_back(distancias(robots[i]));
    memo.resize(robots.size(), vector<int>(1 << refugios.size(), -1));
    return asignar(0, 0);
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
