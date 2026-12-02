// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 30/10/2026

#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

struct Equipo {
    string nombre;
    int partidosJugados;
    int victorias;
    int puntosTotales;
};

void registrar(vector<Equipo> &v, int n) {
    for (int i = 0; i < n; i++) {
        Equipo e;
        cout << "Nombre del equipo " << i + 1 << ": ";
        getline(cin, e.nombre);
        e.partidosJugados = 0;
        e.victorias = 0;
        e.puntosTotales = 0;
        v.push_back(e);
    }
}

void simular(vector<Equipo> &v) {
    if (v.size() < 2) {
        cout << "Se necesitan al menos 2 equipos" << endl;
        return;
    }

    int a = rand() % v.size();
    int b = rand() % v.size();
    while (b == a) {
        b = rand() % v.size();
    }

    cout << "\nPartido: " << v[a].nombre << " vs " << v[b].nombre << endl;

    int gan, per;
    if (rand() % 2 == 0) {
        gan = a;
        per = b;
    } else {
        gan = b;
        per = a;
    }

    v[gan].victorias++;
    v[gan].partidosJugados++;
    v[gan].puntosTotales += 3;
    v[per].partidosJugados++;

    cout << "Ganador: " << v[gan].nombre << endl;
}

bool comparar(Equipo x, Equipo y) {
    return x.puntosTotales > y.puntosTotales;
}

void clasificar(vector<Equipo> &v) {
    sort(v.begin(), v.end(), comparar);
}

void tabla(vector<Equipo> &v) {
    cout << "\nPosicion | Equipo | Jugados | Victorias | Puntos" << endl;
    for (int i = 0; i < v.size(); i++) {
        cout << i + 1 << " | " << v[i].nombre << " | " << v[i].partidosJugados
             << " | " << v[i].victorias << " | " << v[i].puntosTotales << endl;
    }
}

int main() {
    srand(time(0));
    vector<Equipo> equipos;
    int n, partidos;

    cout << "Cuantos equipos: ";
    cin >> n;
    cin.ignore();

    registrar(equipos, n);

    cout << "Cuantos partidos simular: ";
    cin >> partidos;

    for (int i = 0; i < partidos; i++) {
        simular(equipos);
    }

    clasificar(equipos);
    tabla(equipos);

    return 0;
}