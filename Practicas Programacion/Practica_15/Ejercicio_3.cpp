// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 09/12/2026
// Número de ejercicio: 1

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

struct Registro
{
    string placa;
    string tipo;
    int horaEntrada;
    int horaSalida;
    int horas;
    double monto;
};

bool leerEntradas(string nombreArchivo, vector<Registro> &v)
{
    ifstream archi(nombreArchivo);

    if (!archi.is_open())
    {
        cout << "Error al abrir entradas";
        return false;
    }

    Registro r;

    while (getline(archi, r.placa, ';'))
    {
        getline(archi, r.tipo, ';');
        archi >> r.horaEntrada;

        r.horaSalida = -1;
        r.horas = 0;
        r.monto = 0;

        v.push_back(r);

        archi.ignore();
    }

    archi.close();
    return true;
}
void leerSalidas(string nombreArchivo, vector<Registro> &v)
{
    ifstream archi(nombreArchivo);

    if (!archi.is_open())
    {
        cout << "Error al abrir salidas";
        return;
    }

    string placa;
    int salida;

    while (getline(archi, placa, ';'))
    {
        archi >> salida;

        for (int i = 0; i < v.size(); i++)
        {
            if (v[i].placa == placa)
            {
                v[i].horaSalida = salida;
            }
        }

        archi.ignore();
    }

    archi.close();
}

void calcular(vector<Registro> &v)
{
    for (int i = 0; i < v.size(); i++)
    {
        if (v[i].horaSalida != -1)
        {
            v[i].horas = v[i].horaSalida - v[i].horaEntrada;

            if (v[i].tipo == "AUTO")
                v[i].monto = v[i].horas * 5;

            else if (v[i].tipo == "MOTO")
                v[i].monto = v[i].horas * 3;

            else if (v[i].tipo == "CAMIONETA")
                v[i].monto = v[i].horas * 8;
        }
    }
}

// TOTAL RECAUDADO
double totalRecaudado(vector<Registro> v)
{
    double total = 0;

    for (int i = 0; i < v.size(); i++)
    {
        total += v[i].monto;
    }

    return total;
}

// GENERAR REPORTE
void generarReporte(vector<Registro> v)
{
    ofstream archi("reporte.txt");

    for (int i = 0; i < v.size(); i++)
    {
        archi << v[i].placa << ";";
        archi << v[i].tipo << ";";
        archi << v[i].horaEntrada << ";";
        archi << v[i].horaSalida << ";";
        archi << v[i].horas << ";";
        archi << v[i].monto << endl;
    }

    archi.close();
}

int main()
{
    vector<Registro> v;

    if (!leerEntradas("entradas.txt", v))
        return 0;

    leerSalidas("salidas.txt", v);

    calcular(v);

    cout << "REPORTE DEL PARQUEO" << endl;

    for (int i = 0; i < v.size(); i++)
    {
        cout << "\nPlaca: " << v[i].placa << endl;
        cout << "Tipo: " << v[i].tipo << endl;
        cout << "Entrada: " << v[i].horaEntrada << endl;
        cout << "Salida: " << v[i].horaSalida << endl;
        cout << "Horas: " << v[i].horas << endl;
        cout << "Monto: " << v[i].monto << " Bs." << endl;
    }

    cout << "\nTotal recaudado: "
         << totalRecaudado(v) << " Bs." << endl;

    generarReporte(v);

    cout << "Reporte guardado en reporte.txt" << endl;

    return 0;
}