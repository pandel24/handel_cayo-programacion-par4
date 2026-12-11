// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 09/12/2026
// Número de ejercicio: 1
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>
using namespace std;

struct Venta
{
    string sucursal, vendedor;
    double monto;
};

struct ResumenSucursal
{
    string nombre;
    int cantidadVentas;
    double total;
};

void leerVentas(string nombreArchivo, vector<Venta> &v)
{
    ifstream archi(nombreArchivo);
    string linea, suc, vend, monto;
    int descartadas = 0;

    while (getline(archi, linea))
    {
        stringstream ss(linea);
        Venta x;

        if (getline(ss, x.sucursal, ';') &&
            getline(ss, x.vendedor, ';') &&
            getline(ss, monto, ';') &&
            !getline(ss, suc, ';'))
        {

            x.monto = stod(monto);

            if (x.monto > 0)
                v.push_back(x);
            else
                descartadas++;
        }
        else
        {
            descartadas++;
        }
    }

    cout << "Lineas descartadas: " << descartadas << endl;
}

string mejorVendedor(vector<Venta> v)
{
    vector<string> nombres;
    vector<double> totales;

    for (int i = 0; i < v.size(); i++)
    {
        int pos = -1;

        for (int j = 0; j < nombres.size(); j++)
            if (nombres[j] == v[i].vendedor)
                pos = j;

        if (pos == -1)
        {
            nombres.push_back(v[i].vendedor);
            totales.push_back(v[i].monto);
        }
        else
        {
            totales[pos] += v[i].monto;
        }
    }

    int mayor = 0;

    for (int i = 1; i < totales.size(); i++)
        if (totales[i] > totales[mayor])
            mayor = i;

    if (nombres.size() == 0)
        return "Ninguno";

    return nombres[mayor];
}

void generarResumen(vector<ResumenSucursal> resumen, string nombreArchivo)
{
    ofstream archi(nombreArchivo);

    double general = 0;
    int cantidad = 0;

    archi << fixed << setprecision(2);
    archi << left << setw(15) << "SUCURSAL"
          << setw(15) << "N VENTAS"
          << setw(15) << "TOTAL"
          << "%" << endl;

    for (int i = 0; i < resumen.size(); i++)
    {
        double porcentaje = 0;

        if (resumen[i].total > 0)
            porcentaje = resumen[i].total;

        general += resumen[i].total;
        cantidad += resumen[i].cantidadVentas;

        archi << left << setw(15) << resumen[i].nombre
              << setw(15) << resumen[i].cantidadVentas
              << setw(15) << resumen[i].total
              << porcentaje << endl;
    }

    archi << "\nTOTAL GENERAL: " << general << endl;
}