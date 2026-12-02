// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 26-11-2026
// Número de ejercicio: 6

#include <iostream>
#include <vector>
using namespace std;

bool iguales(vector<int> &a, vector<int> &b, int i)
{
    if (a.size() != b.size())
    {
        return false;
    }
    if (i == a.size())
    {
        return true;
    }
    if (a[i] != b[i])
    {
        return false;
    }
    return iguales(a, b, i + 1);
}

void llenar(vector<int> &v, int num)
{
    int x;
    for (int i = 0; i < num; i++)
    {
        cout << "Elemento " << i + 1 << ": ";
        cin >> x;
        v.push_back(x);
    }
}

int main()
{
    vector<int> a, b;
    int n1, n2;

    cout << "Tamaño del primer vector: ";
    cin >> n1;
    llenar(a, n1);

    cout << "\nTamaño del segundo vector: ";
    cin >> n2;
    llenar(b, n2);

    if (iguales(a, b, 0))
    {
        cout << "\nLos vectores son iguales" << endl;
    }
    else
    {
        cout << "\nLos vectores son diferentes" << endl;
    }

    return 0;
}