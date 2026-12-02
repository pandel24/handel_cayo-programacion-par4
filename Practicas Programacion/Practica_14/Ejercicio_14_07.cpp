// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 26-11-2026
// Número de ejercicio: 7

#include <iostream>
using namespace std;

long long cuad(int n)
{
    if (n <= 0)
    {
        return 0;
    }
    return (long long)n * n + cuad(n - 1);
}

int main()
{
    int n;

    cout << "Ingresa n: ";
    cin >> n;

    if (n < 1)
    {
        cout << "n debe ser mayor o igual a 1" << endl;
        return 1;
    }

    cout << "Q(" << n << ") = " << cuad(n) << endl;

    return 0;
}