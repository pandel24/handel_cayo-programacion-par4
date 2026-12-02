// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 30/10/2026

#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Producto
{
    string nombre;
    string codigo;
    double precio;
};

void caro_barato(vector<Producto> &v)
{
    int mayor = 0;
    int menor = 0;

    for (int i = 1; i < v.size(); i++)
    {
        if (v[i].precio > v[mayor].precio)
            mayor = i;
        if (v[i].precio < v[menor].precio)
            menor = i;
    }

    cout << "\nMas caro: " << v[mayor].nombre << " - " << v[mayor].precio << endl;
    cout << "Mas barato: " << v[menor].nombre << " - " << v[menor].precio << endl;
}

int main()
{
    vector<Producto> prods;
    int n;

    cout << "Cuantos productos: ";
    cin >> n;
    cin.ignore();

    for (int i = 0; i < n; i++)
    {
        Producto p;
        cout << "\nProducto " << i + 1 << endl;
        cout << "Nombre: ";
        getline(cin, p.nombre);
        cout << "Codigo: ";
        getline(cin, p.codigo);
        cout << "Precio: ";
        cin >> p.precio;
        cin.ignore();
        prods.push_back(p);
    }

    if (prods.size() > 0)
    {
        caro_barato(prods);
    }

    return 0;
}