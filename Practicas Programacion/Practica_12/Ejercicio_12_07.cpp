// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 16/11/2026

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

int main()
{
    ifstream ent("calificaciones.txt");
    ofstream sal("promedios.txt");
    string lin, nom;
    double nota, suma;
    int cant;

    if (!ent)
    {
        cout << "No se pudo abrir calificaciones.txt" << endl;
        return 1;
    }

    while (getline(ent, lin))
    {
        istringstream ss(lin);
        ss >> nom;
        suma = 0;
        cant = 0;

        while (ss >> nota)
        {
            suma += nota;
            cant++;
        }

        if (cant > 0)
        {
            sal << nom << " " << suma / cant << endl;
        }
    }

    ent.close();
    sal.close();

    cout << "Promedios guardados en promedios.txt" << endl;

    return 0;
}