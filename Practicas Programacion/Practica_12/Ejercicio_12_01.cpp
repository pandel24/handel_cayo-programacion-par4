// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 16/11/2026

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main()
{
    int n;
    string nom;

    cout << "Cuantos nombres: ";
    cin >> n;
    cin.ignore();

    ofstream sal("nombres.txt");
    for (int i = 0; i < n; i++)
    {
        cout << "Nombre " << i + 1 << ": ";
        getline(cin, nom);
        sal << nom << endl;
    }
    sal.close();

    ifstream ent("nombres.txt");
    cout << "\nNombres guardados:" << endl;
    while (getline(ent, nom))
    {
        cout << nom << endl;
    }
    ent.close();

    return 0;
}