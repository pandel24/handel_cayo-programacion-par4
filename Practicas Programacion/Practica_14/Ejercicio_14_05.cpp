// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 26-11-2026
// Número de ejercicio: 5

#include <iostream>
#include <vector>
using namespace std;

int suma_vec(vector<int> &v, int i)
{
    if (i == v.size())
    {
        return 0;
    }
    return v[i] + suma_vec(v, i + 1);
}

int main()
{
    vector<int> v;
    int n, x;

    cout << "Cuantos elementos: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Elemento " << i + 1 << ": ";
        cin >> x;
        v.push_back(x);
    }

    cout << "La suma de los elementos es: " << suma_vec(v, 0) << endl;

    return 0;
}