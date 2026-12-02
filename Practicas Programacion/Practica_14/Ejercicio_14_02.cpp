// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 26-11-2026
// Número de ejercicio: 2

#include <iostream>
using namespace std;

long long potencia(int a, int n) {
    if (n == 0) {
        return 1;
    }
    return a * potencia(a, n - 1);
}

int main() {
    int a, n;

    cout << "Base: ";
    cin >> a;
    cout << "Exponente: ";
    cin >> n;

    if (n < 0) {
        cout << "El exponente no puede ser negativo" << endl;
        return 1;
    }

    cout << a << " elevado a " << n << " = " << potencia(a, n) << endl;

    return 0;
}