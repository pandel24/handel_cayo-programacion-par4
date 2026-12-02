// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 30/10/2026

#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Cancion
{
    string titulo;
    string artista;
    int duracionSegundos;
};

void duracion_total(vector<Cancion> &v)
{
    int tot = 0;
    for (int i = 0; i < v.size(); i++)
    {
        tot += v[i].duracionSegundos;
    }
    int min = tot / 60;
    int seg = tot % 60;
    cout << "Duracion total: " << min << " minutos y " << seg << " segundos" << endl;
}

int main()
{
    vector<Cancion> canciones;
    int n;

    cout << "Cuantas canciones: ";
    cin >> n;
    cin.ignore();

    for (int i = 0; i < n; i++)
    {
        Cancion c;
        cout << "\nCancion " << i + 1 << endl;
        cout << "Titulo: ";
        getline(cin, c.titulo);
        cout << "Artista: ";
        getline(cin, c.artista);
        cout << "Duracion en segundos: ";
        cin >> c.duracionSegundos;
        cin.ignore();
        canciones.push_back(c);
    }

    duracion_total(canciones);

    return 0;
}