#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class HashTable{
    private:
        struct nodo{
            int id;
            int veces;
            nodo *sig;
        };
        int tam;
        nodo **tabla;
        int hash(int id);
    public:
        HashTable(int tam);
        ~HashTable();
        void insertar(int id);
        void cargar(string fichero);
        int sacarMenor();
};

HashTable::HashTable(int tam){
    this->tam = tam;
    tabla = new nodo*[tam];
    for(int i = 0; i < tam; i++)
        tabla[i] = NULL;
}

HashTable::~HashTable(){
    for(int i = 0; i < tam; i++){
        nodo *p = tabla[i];
        while(p != NULL){
            nodo *ant = p;
            p = p->sig;
            delete ant;
        }
    }
    delete[] tabla;
}

int HashTable::hash(int id){
    return id % tam;
}

void HashTable::insertar(int id){
    int h = hash(id);
    nodo *p = tabla[h];
    while(p != NULL && p->id != id)
        p = p->sig;
    if(p != NULL)
        p->veces++;
    else{
        nodo *nuevo = new nodo;
        nuevo->id = id;
        nuevo->veces = 1;
        nuevo->sig = tabla[h];
        tabla[h] = nuevo;
    }
}

void HashTable::cargar(string fichero){
    fstream inputf(fichero);
    int id;
    while(inputf >> id)
        insertar(id);
    inputf.close();
}

int HashTable::sacarMenor(){
    nodo *mejor = NULL;
    for(int i = 0; i < tam; i++){
        nodo *p = tabla[i];
        while(p != NULL){
            if(p->veces > 0 && (mejor == NULL || p->veces < mejor->veces))
                mejor = p;
            p = p->sig;
        }
    }
    if(mejor == NULL)
        return 0;
    cout << "ID " << mejor->id << ": " << mejor->veces << " veces" << endl;
    mejor->veces = 0;
    return mejor->id;
}

int main(int argc, char *argv[]){
    string fichero = "input.txt";
    if(argc > 1)
        fichero = argv[1];
    HashTable tabla(769);
    tabla.cargar(fichero);
    long long resultado = 1;
    for(int i = 0; i < 3; i++)
        resultado *= tabla.sacarMenor();
    cout << "Resultado: " << resultado << endl;
    return 0;
}
