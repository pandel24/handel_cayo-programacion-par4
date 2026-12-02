// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 16/11/2026

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

int main()
{
    ifstream ent("productos.txt");
    vector<string> nombres;
    vector<double> precios;
    string nom, busq;
    double pre, nuevo;
    bool hallado = false;

    if (!ent)
    {
        cout << "No se pudo abrir productos.txt" << endl;
        return 1;
    }

    while (ent >> nom >> pre)
    {
        nombres.push_back(nom);
        precios.push_back(pre);
    }
    ent.close();

    cout << "Producto a actualizar: ";
    cin >> busq;
    cout << "Nuevo precio: ";
    cin >> nuevo;

    for (int i = 0; i < nombres.size(); i++)
    {
        if (nombres[i] == busq)
        {
            precios[i] = nuevo;
            hallado = true;
        }
    }

    if (!hallado)
    {
        cout << "El producto no existe" << endl;
        return 0;
    }

    ofstream sal("productos.txt");
    for (int i = 0; i < nombres.size(); i++)
    {
        sal << nombres[i] << " " << precios[i] << endl;
    }
    sal.close();

    cout << "Precio actualizado" << endl;

    return 0;
}