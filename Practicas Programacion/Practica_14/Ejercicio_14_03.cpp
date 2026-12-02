// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 26-11-2026
// Número de ejercicio: 3

#include <iostream>
using namespace std;

long long fib(int n)
{
    if (n == 0)
    {
        return 0;
    }
    if (n == 1)
    {
        return 1;
    }
    return fib(n - 1) + fib(n - 2);
}

int main()
{
    int n;

    cout << "Que posicion de Fibonacci quieres (empieza en 0): ";
    cin >> n;

    if (n < 0)
    {
        cout << "La posicion no puede ser negativa" << endl;
        return 1;
    }

    cout << "El numero en la posicion " << n << " es " << fib(n) << endl;

    return 0;
}