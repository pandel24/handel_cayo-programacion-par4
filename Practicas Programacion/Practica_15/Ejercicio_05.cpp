// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 09/12/2026
// Número de ejercicio: 1
#include <iostream>
using namespace std;

struct Paciente
{
    string nombre;
    int edad;
    int presionSistolica;
    int presionDiastolica;
    double temperatura;
    int frecuenciaCardiaca;
    int saturacionOxigeno;
};

Paciente registrarPaciente()
{
    Paciente p;

    cout << "Nombre: ";
    getline(cin, p.nombre);

    do
    {
        cout << "Edad: ";
        cin >> p.edad;
    } while (p.edad < 0 || p.edad > 120);

    do
    {
        cout << "Presion sistolica: ";
        cin >> p.presionSistolica;
    } while (p.presionSistolica < 70 || p.presionSistolica > 250);

    do
    {
        cout << "Presion diastolica: ";
        cin >> p.presionDiastolica;
    } while (p.presionDiastolica < 40 || p.presionDiastolica > 150);

    do
    {
        cout << "Temperatura: ";
        cin >> p.temperatura;
    } while (p.temperatura < 34 || p.temperatura > 42);

    do
    {
        cout << "Frecuencia cardiaca: ";
        cin >> p.frecuenciaCardiaca;
    } while (p.frecuenciaCardiaca < 30 || p.frecuenciaCardiaca > 220);

    do
    {
        cout << "Saturacion de oxigeno: ";
        cin >> p.saturacionOxigeno;
    } while (p.saturacionOxigeno < 50 || p.saturacionOxigeno > 100);

    return p;
}

void mostrarReporte(const Paciente &p)
{
    cout << "\n--- REPORTE DEL PACIENTE ---\n";
    cout << "Nombre: " << p.nombre << endl;
    cout << "Edad: " << p.edad << endl;
    cout << "Presion: " << p.presionSistolica << "/" << p.presionDiastolica << endl;
    cout << "Temperatura: " << p.temperatura << endl;
    cout << "Frecuencia cardiaca: " << p.frecuenciaCardiaca << endl;
    cout << "Saturacion: " << p.saturacionOxigeno << "%" << endl;

    if (p.temperatura >= 38)
        cout << "Temperatura: Alta" << endl;
    else
        cout << "Temperatura: Normal" << endl;

    if (p.presionSistolica >= 140 || p.presionDiastolica >= 90)
        cout << "Presion: Alta" << endl;
    else
        cout << "Presion: Normal" << endl;

    if (p.saturacionOxigeno < 90 || p.frecuenciaCardiaca > 120 ||
        p.temperatura >= 40 || p.presionSistolica >= 180)
    {
        cout << "Prioridad: URGENTE" << endl;
        cout << "Paciente de riesgo alto" << endl;
        cout << "Requiere atencion inmediata" << endl;
    }
    else
    {
        cout << "Prioridad: NORMAL" << endl;
        cout << "Paciente sin riesgo alto" << endl;
        cout << "No requiere atencion inmediata" << endl;
    }
}

int main()
{
    Paciente p;

    p = registrarPaciente();
    mostrarReporte(p);

    return 0;
}