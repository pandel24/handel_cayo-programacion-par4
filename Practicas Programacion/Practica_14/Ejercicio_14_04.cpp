// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 26-11-2026
// Número de ejercicio: 4

#include <iostream>
using namespace std;

int mcd(int a, int b)
{
    if (b == 0)
    {
        return a;
    }
    return mcd(b, a % b);
}

int main()
{
    int a, b;

    cout << "Primer numero: ";
    cin >> a;
    cout << "Segundo numero: ";
    cin >> b;

    if (a < 0)
        a = -a;
    if (b < 0)
        b = -b;

    cout << "El mcd de " << a << " y " << b << " es " << mcd(a, b) << endl;

    return 0;
}