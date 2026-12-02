// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 26-11-2026
// Número de ejercicio: 1

#include <iostream>
using namespace std;

int suma_dig(int n) {
    if (n < 10) {
        return n;
    }
    return n % 10 + suma_dig(n / 10);
}

int main() {
    int n;

    cout << "Ingresa un numero entero positivo: ";
    cin >> n;

    if (n <= 0) {
        cout << "El numero debe ser positivo" << endl;
        return 1;
    }

    cout << "La suma de sus digitos es: " << suma_dig(n) << endl;

    return 0;
}