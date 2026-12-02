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
    ifstream ent("documento.txt");
    string lin, pal;
    int lineas = 0, palabras = 0, chars = 0;

    if (!ent)
    {
        cout << "No se pudo abrir documento.txt" << endl;
        return 1;
    }

    while (getline(ent, lin))
    {
        lineas++;
        chars += lin.size();

        istringstream ss(lin);
        while (ss >> pal)
        {
            palabras++;
        }
    }
    ent.close();

    cout << "Lineas: " << lineas << endl;
    cout << "Palabras: " << palabras << endl;
    cout << "Caracteres: " << chars << endl;

    return 0;
}