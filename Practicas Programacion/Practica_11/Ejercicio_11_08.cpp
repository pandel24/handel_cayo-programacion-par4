// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 30/10/2026

#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Estudiante
{
    string nombres;
    int notaFinal;
};

void filtrar(vector<Estudiante> &v)
{
    vector<string> apr;
    vector<string> rep;

    for (int i = 0; i < v.size(); i++)
    {
        if (v[i].notaFinal >= 60)
        {
            apr.push_back(v[i].nombres);
        }
        else
        {
            rep.push_back(v[i].nombres);
        }
    }

    cout << "\nAprobados:" << endl;
    for (int i = 0; i < apr.size(); i++)
    {
        cout << "- " << apr[i] << endl;
    }

    cout << "\nReprobados:" << endl;
    for (int i = 0; i < rep.size(); i++)
    {
        cout << "- " << rep[i] << endl;
    }
}

int main()
{
    srand(time(0));
    vector<Estudiante> est;
    int n;

    cout << "Cuantos estudiantes: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        Estudiante e;
        e.nombres = "Estudiante " + to_string(i + 1);
        e.notaFinal = rand() % 101;
        est.push_back(e);
        cout << e.nombres << " -> " << e.notaFinal << endl;
    }

    filtrar(est);

    return 0;
}