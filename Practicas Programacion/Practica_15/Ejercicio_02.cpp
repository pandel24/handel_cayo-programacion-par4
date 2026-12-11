// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 09/12/2026
// Número de ejercicio: 1

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

struct Fecha
{
    int dia;
    int mes;
    int anio;
};

struct Cita
{
    int codigo;
    string paciente;
    Fecha fecha;
    int hora;
    int duracionMin;
    bool atendida;
};

// VALIDAR FECHA
bool fechaValida(Fecha f)
{
    if (f.anio < 1 || f.mes < 1 || f.mes > 12 || f.dia < 1)
        return false;

    if (f.mes == 2 && f.dia > 28)
        return false;

    if ((f.mes == 4 || f.mes == 6 || f.mes == 9 || f.mes == 11) && f.dia > 30)
        return false;

    if (f.dia > 31)
        return false;

    return true;
}

// REGISTRAR CITAS
vector<Cita> registrarCitas()
{
    int n;
    cout << "Cantidad de citas: ";
    cin >> n;

    vector<Cita> v;

    for (int i = 0; i < n; i++)
    {
        Cita c;
        bool valido;

        cout << "\n--- CITA " << i + 1 << " ---\n";

        // CODIGO
        do
        {
            valido = true;

            cout << "Codigo: ";
            cin >> c.codigo;

            for (int j = 0; j < v.size(); j++)
            {
                if (v[j].codigo == c.codigo)
                    valido = false;
            }

            if (!valido)
                cout << "Codigo repetido. Intente nuevamente.\n";

        } while (!valido);

        // PACIENTE
        cout << "Paciente: ";
        cin >> c.paciente;

        // FECHA
        do
        {
            cout << "Dia: ";
            cin >> c.fecha.dia;

            cout << "Mes: ";
            cin >> c.fecha.mes;

            cout << "Anio: ";
            cin >> c.fecha.anio;

            if (!fechaValida(c.fecha))
                cout << "Fecha invalida.\n";

        } while (!fechaValida(c.fecha));

        // HORA
        do
        {
            cout << "Hora (7 a 19): ";
            cin >> c.hora;

        } while (c.hora < 7 || c.hora > 19);

        // DURACION
        do
        {
            cout << "Duracion (15 a 60): ";
            cin >> c.duracionMin;

        } while (c.duracionMin < 15 || c.duracionMin > 60);

        // ATENDIDA
        cout << "Atendida (1=Si, 0=No): ";
        cin >> c.atendida;

        // VALIDAR CRUCE DE CITAS
        valido = true;

        int inicio = c.hora * 60;
        int fin = inicio + c.duracionMin;

        for (int j = 0; j < v.size(); j++)
        {
            if (c.fecha.dia == v[j].fecha.dia &&
                c.fecha.mes == v[j].fecha.mes &&
                c.fecha.anio == v[j].fecha.anio)
            {
                int inicio2 = v[j].hora * 60;
                int fin2 = inicio2 + v[j].duracionMin;

                if (inicio < fin2 && inicio2 < fin)
                    valido = false;
            }
        }

        if (!valido)
        {
            cout << "Horario ocupado. Registre nuevamente la cita.\n";
            i--;
        }
        else
        {
            v.push_back(c);
        }
    }

    return v;
}

// ORDENAR CITAS
void ordenarCitas(vector<Cita> &v)
{
    for (int i = 0; i < v.size() - 1; i++)
    {
        for (int j = 0; j < v.size() - 1 - i; j++)
        {
            bool cambiar = false;

            if (v[j].fecha.anio > v[j + 1].fecha.anio)
                cambiar = true;

            else if (v[j].fecha.anio == v[j + 1].fecha.anio &&
                     v[j].fecha.mes > v[j + 1].fecha.mes)
                cambiar = true;

            else if (v[j].fecha.anio == v[j + 1].fecha.anio &&
                     v[j].fecha.mes == v[j + 1].fecha.mes &&
                     v[j].fecha.dia > v[j + 1].fecha.dia)
                cambiar = true;

            else if (v[j].fecha.anio == v[j + 1].fecha.anio &&
                     v[j].fecha.mes == v[j + 1].fecha.mes &&
                     v[j].fecha.dia == v[j + 1].fecha.dia &&
                     v[j].hora > v[j + 1].hora)
                cambiar = true;

            if (cambiar)
            {
                Cita aux = v[j];
                v[j] = v[j + 1];
                v[j + 1] = aux;
            }
        }
    }
}

// LISTAR CITAS
void listarCitas(vector<Cita> v)
{
    ordenarCitas(v);

    cout << "\n========== AGENDA MEDICA ==========\n\n";

    cout << left
         << setw(10) << "Codigo"
         << setw(16) << "Paciente"
         << setw(15) << "Fecha"
         << setw(10) << "Hora"
         << setw(12) << "Duracion"
         << setw(10) << "Atendida" << endl;

    cout << string(73, '-') << endl;

    for (int i = 0; i < v.size(); i++)
    {
        cout << left
             << setw(10) << v[i].codigo
             << setw(16) << v[i].paciente;

        cout << right
             << setw(2) << v[i].fecha.dia << "/"
             << setw(2) << v[i].fecha.mes << "/"
             << v[i].fecha.anio;

        cout << "   "
             << setw(5) << v[i].hora << ":00"
             << setw(10) << v[i].duracionMin
             << setw(10) << (v[i].atendida ? "Si" : "No")
             << endl;
    }
}

// PROGRAMA PRINCIPAL
int main()
{
    vector<Cita> agenda;

    agenda = registrarCitas();

    listarCitas(agenda);

    return 0;
}
