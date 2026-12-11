// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 09/12/2026
// Número de ejercicio: 1

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

bool existeArchivo(string nombre)
{
    ifstream archi(nombre);
    return archi.is_open();
}

int contarLineas(string nombre)
{
    ifstream archi(nombre);
    string linea;
    int cont = 0;

    while (getline(archi, linea))
        cont++;

    return cont;
}

void compararArchivos(string a, string b,
                      int &iguales, int &diferentes,
                      int &solo1, int &solo2)
{
    ifstream archi1(a), archi2(b);
    string l1, l2;
    int num = 1, mostradas = 0;

    iguales = diferentes = solo1 = solo2 = 0;

    while (true)
    {
        bool x = bool(getline(archi1, l1));
        bool y = bool(getline(archi2, l2));
        if (!x && !y)
            break;

        if (x && y)
        {
            if (l1 == l2)
                iguales++;
            else
            {
                diferentes++;

                if (mostradas < 5)
                {
                    cout << "\nLinea " << num << endl;
                    cout << "Original: " << l1 << endl;
                    cout << "Copia: " << l2 << endl;
                    mostradas++;
                }
            }
        }
        else if (x)
            solo1++;
        else
            solo2++;

        num++;
    }
}

int main()
{
    string a = "original.txt", b = "copia.txt";

    if (!existeArchivo(a) || !existeArchivo(b))
    {
        cout << "Error al abrir archivos";
        return 0;
    }

    int iguales, diferentes, solo1, solo2;

    compararArchivos(a, b, iguales, diferentes, solo1, solo2);

    cout << "\nIguales: " << iguales;
    cout << "\nDiferentes: " << diferentes;
    cout << "\nSolo archivo 1: " << solo1;
    cout << "\nSolo archivo 2: " << solo2;

    cout << "\nLineas original: " << contarLineas(a);
    cout << "\nLineas copia: " << contarLineas(b);

    return 0;
}
