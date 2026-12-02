// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 16/11/2026

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main()
{
    ifstream ent("temperaturas.txt");
    ofstream sal("altas_temperaturas.txt");
    string ciudad;
    double temp, n;
    int cont = 0;

    if (!ent)
    {
        cout << "No se pudo abrir temperaturas.txt" << endl;
        return 1;
    }

    cout << "Mostrar ciudades con mas de (grados C): ";
    cin >> n;

    while (ent >> ciudad >> temp)
    {
        if (temp > n)
        {
            sal << ciudad << " " << temp << endl;
            cont++;
        }
    }

    ent.close();
    sal.close();

    cout << cont << " ciudades guardadas en altas_temperaturas.txt" << endl;

    return 0;
}