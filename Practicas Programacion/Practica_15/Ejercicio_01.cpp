// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 09/12/2026
// Número de ejercicio: 1
#include <iostream>
#include <string>
#include <vector>
using namespace std;
struct Mascota
{
    string nombre;
    string especie;
    int edad;
    double peso;
};
vector<Mascota> registrar(int n)
{
    vector<Mascota> v;
    Mascota aux;
    while (n--)
    {
        /* code */

        cin >> aux.nombre;
        cin >> aux.especie;
        cin >> aux.edad;
        cin >> aux.peso;
        if (aux.nombre != "" && aux.edad > 0 && aux.peso > 0)
        {
            v.push_back(aux);
        }
    }
    return v;
}
double calcular(const Mascota &m)
{
    double dosis = m.peso * 0.5;
    if (m.edad < 12)
    {
        dosis = dosis + 1.10;
    }
    return dosis;
}
void mostrar(const vector<Mascota> &v)
{
    for (int i = 0; i < v.size(); i++)
    {
        cout << v[i].nombre << " ";
        cout << v[i].especie << " ";
        cout << v[i].edad / 12 << " años ";
        cout << v[i].edad % 12 << " meses ";
        cout << v[i].peso << " kg ";
        cout << calcular(v[i]) << " ml";

        cout << endl;
    }
}
int main()
{

    vector<Mascota> mascotas;

    mascotas = registrar(5);

    mostrar(mascotas);

    return 0;
}
