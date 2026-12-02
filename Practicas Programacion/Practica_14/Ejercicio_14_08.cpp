// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 26-11-2026
// Número de ejercicio: 8

#include <iostream>
using namespace std;

void ullman(long long n)
{
    cout << n << " ";
    if (n == 1)
    {
        return;
    }
    if (n % 2 == 0)
    {
        ullman(n / 2);
    }
    else
    {
        ullman(3 * n + 1);
    }
}

int main()
{
    long long n;

    cout << "Ingresa un entero mayor a 1: ";
    cin >> n;

    if (n <= 1)
    {
        cout << "El numero debe ser mayor a 1" << endl;
        return 1;
    }

    ullman(n);
    cout << endl;

    return 0;
}