// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 16/11/2026

#include <iostream>
#include <fstream>
using namespace std;

int main()
{
    ifstream ent("mensaje.txt");
    ofstream sal("mensaje_cifrado.txt");
    char c;
    int desp = 3;

    if (!ent)
    {
        cout << "No se pudo abrir mensaje.txt" << endl;
        return 1;
    }

    while (ent.get(c))
    {
        if (c >= 'A' && c <= 'Z')
        {
            c = (c - 'A' + desp) % 26 + 'A';
        }
        else if (c >= 'a' && c <= 'z')
        {
            c = (c - 'a' + desp) % 26 + 'a';
        }
        sal.put(c);
    }

    ent.close();
    sal.close();

    cout << "Mensaje cifrado guardado en mensaje_cifrado.txt" << endl;

    return 0;
}