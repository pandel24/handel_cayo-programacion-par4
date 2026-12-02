// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 16/11/2026

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

void registrar()
{
    int n, edad;
    double prom;
    string nom;

    cout << "Cuantos estudiantes: ";
    cin >> n;

    ofstream sal("estudiantes.txt", ios::app);
    for (int i = 0; i < n; i++)
    {
        cout << "\nEstudiante " << i + 1 << endl;
        cout << "Nombre (una palabra): ";
        cin >> nom;
        cout << "Edad: ";
        cin >> edad;
        cout << "Promedio: ";
        cin >> prom;
        sal << nom << " " << edad << " " << prom << endl;
    }
    sal.close();
}

void mostrar()
{
    ifstream ent("estudiantes.txt");
    string nom;
    int edad;
    double prom;

    if (!ent)
    {
        cout << "Todavia no hay estudiantes registrados" << endl;
        return;
    }

    cout << "\n"
         << left << setw(15) << "Nombre" << setw(8) << "Edad" << setw(10) << "Promedio" << endl;
    cout << "--------------------------------" << endl;
    while (ent >> nom >> edad >> prom)
    {
        cout << left << setw(15) << nom << setw(8) << edad << setw(10) << prom << endl;
    }
    ent.close();
}

int main()
{
    int op;

    do
    {
        cout << "\n1. Registrar estudiantes" << endl;
        cout << "2. Mostrar estudiantes" << endl;
        cout << "3. Salir" << endl;
        cout << "Opcion: ";
        cin >> op;

        if (op == 1)
            registrar();
        else if (op == 2)
            mostrar();
    } while (op != 3);

    return 0;
}