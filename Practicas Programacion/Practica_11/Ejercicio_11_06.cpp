// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 30/10/2026

#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Contacto
{
    string nombreCompleto;
    int telefono;
};

void buscar(vector<Contacto> &v, string txt)
{
    bool hay = false;
    for (int i = 0; i < v.size(); i++)
    {
        if (v[i].nombreCompleto.find(txt) != string::npos)
        {
            cout << v[i].nombreCompleto << " - " << v[i].telefono << endl;
            hay = true;
        }
    }
    if (!hay)
    {
        cout << "No se encontro ningun contacto" << endl;
    }
}

int main()
{
    vector<Contacto> contactos;
    int n;
    string txt;

    cout << "Cuantos contactos: ";
    cin >> n;
    cin.ignore();

    for (int i = 0; i < n; i++)
    {
        Contacto c;
        cout << "\nContacto " << i + 1 << endl;
        cout << "Nombre completo: ";
        getline(cin, c.nombreCompleto);
        cout << "Telefono: ";
        cin >> c.telefono;
        cin.ignore();
        contactos.push_back(c);
    }

    cout << "\nBuscar: ";
    getline(cin, txt);

    buscar(contactos, txt);

    return 0;
}