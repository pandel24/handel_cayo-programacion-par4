// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 09/12/2026
// Número de ejercicio: 1
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

bool leerPlantilla(string nombreArchivo, string &contenido)
{
    ifstream archi(nombreArchivo);

    if (!archi.is_open())
        return false;

    string linea;

    while (getline(archi, linea))
        contenido += linea + "\n";

    archi.close();
    return true;
}

int reemplazarTodas(string &texto, string buscar, string reemplazo)
{
    int cont = 0;
    int pos;

    while ((pos = texto.find(buscar)) != -1)
    {
        texto.replace(pos, buscar.length(), reemplazo);
        cont++;
    }

    return cont;
}

bool generarCarta(string plantilla, string nombreArchivo)
{
    string nombre, carrera, semestre, departamento;
    double monto;

    cout << "Nombre: ";
    getline(cin, nombre);

    cout << "Carrera: ";
    getline(cin, carrera);

    cout << "Semestre: ";
    getline(cin, semestre);

    cout << "Monto: ";
    cin >> monto;
    cin.ignore();

    cout << "Departamento: ";
    getline(cin, departamento);

    reemplazarTodas(plantilla, "[NOMBRE]", nombre);
    reemplazarTodas(plantilla, "[CARRERA]", carrera);
    reemplazarTodas(plantilla, "[SEMESTRE]", semestre);
    reemplazarTodas(plantilla, "[MONTO]", to_string(monto));
    reemplazarTodas(plantilla, "[DEPARTAMENTO]", departamento);

    ofstream archi(nombreArchivo);

    if (!archi.is_open())
        return false;

    archi << plantilla;
    archi.close();

    return true;
}

int main()
{
    string plantilla;

    if (!leerPlantilla("plantilla.txt", plantilla))
    {
        cout << "No existe la plantilla";
        return 0;
    }

    if (generarCarta(plantilla, "carta.txt"))
        cout << "Carta generada";
    else
        cout << "Error";

    return 0;
}
