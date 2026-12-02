// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 16/11/2026

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main()
{
    ifstream ent("texto.txt");
    string pal;
    int cont = 0;

    if (!ent)
    {
        cout << "No se pudo abrir texto.txt" << endl;
        return 1;
    }

    while (ent >> pal)
    {
        cont++;
    }
    ent.close();

    cout << "El archivo tiene " << cont << " palabras" << endl;

    return 0;
}