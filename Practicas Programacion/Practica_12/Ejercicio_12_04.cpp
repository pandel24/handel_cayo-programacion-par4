// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 16/11/2026

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main()
{
    ifstream ent("datos.txt");
    string lin, busq;
    int cont = 0;

    if (!ent)
    {
        cout << "No se pudo abrir datos.txt" << endl;
        return 1;
    }

    cout << "Palabra o frase a buscar: ";
    getline(cin, busq);

    if (busq.size() == 0)
    {
        cout << "No ingresaste nada" << endl;
        return 1;
    }

    while (getline(ent, lin))
    {
        size_t pos = lin.find(busq);
        while (pos != string::npos)
        {
            cont++;
            pos = lin.find(busq, pos + busq.size());
        }
    }
    ent.close();

    cout << "\"" << busq << "\" aparece " << cont << " veces" << endl;

    return 0;
}