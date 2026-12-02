// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 30/10/2026

#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Tarea
{
    string descripcion;
    bool completada;
};

void pendientes(vector<Tarea> &v)
{
    bool hay = false;
    for (int i = 0; i < v.size(); i++)
    {
        if (!v[i].completada)
        {
            cout << i << ". " << v[i].descripcion << endl;
            hay = true;
        }
    }
    if (!hay)
    {
        cout << "No hay tareas pendientes" << endl;
    }
}

void completar(vector<Tarea> &v, int idx)
{
    if (idx >= 0 && idx < v.size())
    {
        v[idx].completada = true;
        cout << "Tarea marcada como completada" << endl;
    }
    else
    {
        cout << "Indice invalido" << endl;
    }
}

int main()
{
    vector<Tarea> tareas;
    int n, op, idx;

    cout << "Cuantas tareas: ";
    cin >> n;
    cin.ignore();

    for (int i = 0; i < n; i++)
    {
        Tarea t;
        cout << "Tarea " << i + 1 << ": ";
        getline(cin, t.descripcion);
        t.completada = false;
        tareas.push_back(t);
    }

    do
    {
        cout << "\n1. Ver pendientes" << endl;
        cout << "2. Completar tarea" << endl;
        cout << "3. Salir" << endl;
        cout << "Opcion: ";
        cin >> op;

        if (op == 1)
        {
            pendientes(tareas);
        }
        else if (op == 2)
        {
            cout << "Indice de la tarea: ";
            cin >> idx;
            completar(tareas, idx);
        }
    } while (op != 3);

    return 0;
}