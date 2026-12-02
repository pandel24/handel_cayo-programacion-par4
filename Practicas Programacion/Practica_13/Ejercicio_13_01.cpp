// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 20/11/2026

#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

struct structEstudiante {
    char ci[10];
    char nombres[30];
    char apellidos[30];
};

struct structNotas {
    char ci[10];
    char materia[30];
    int nota;
};

void leer(char *dest, int tam) {
    cin.getline(dest, tam);
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

bool existe_est(char *ci) {
    ifstream f("Estudiantes.bin", ios::binary);
    structEstudiante e;
    while (f.read((char*)&e, sizeof(e))) {
        if (strcmp(e.ci, ci) == 0) return true;
    }
    return false;
}

bool existe_nota(char *ci, char *mat) {
    ifstream f("Notas.bin", ios::binary);
    structNotas n;
    while (f.read((char*)&n, sizeof(n))) {
        if (strcmp(n.ci, ci) == 0 && strcmp(n.materia, mat) == 0) return true;
    }
    return false;
}

void ingresar_est() {
    structEstudiante e;

    cout << "CI: ";
    leer(e.ci, 10);

    if (existe_est(e.ci)) {
        cout << "Ese estudiante ya existe" << endl;
        return;
    }

    cout << "Nombres: ";
    leer(e.nombres, 30);
    cout << "Apellidos: ";
    leer(e.apellidos, 30);

    ofstream f("Estudiantes.bin", ios::binary | ios::app);
    f.write((char*)&e, sizeof(e));
    f.close();

    cout << "Estudiante guardado" << endl;
}

void ingresar_nota() {
    structNotas n;

    cout << "CI del estudiante: ";
    leer(n.ci, 10);

    if (!existe_est(n.ci)) {
        cout << "Ese estudiante no existe" << endl;
        return;
    }

    cout << "Materia: ";
    leer(n.materia, 30);

    if (existe_nota(n.ci, n.materia)) {
        cout << "Ya tiene nota en esa materia" << endl;
        return;
    }

    cout << "Nota: ";
    cin >> n.nota;
    cin.ignore(1000, '\n');

    if (n.nota < 0 || n.nota > 100) {
        cout << "Nota invalida" << endl;
        return;
    }

    ofstream f("Notas.bin", ios::binary | ios::app);
    f.write((char*)&n, sizeof(n));
    f.close();

    cout << "Nota guardada" << endl;
}

void reporte() {
    ifstream f("Estudiantes.bin", ios::binary);
    structEstudiante e;

    if (!f) {
        cout << "No hay estudiantes registrados" << endl;
        return;
    }

    while (f.read((char*)&e, sizeof(e))) {
        cout << "\nCI: " << e.ci << " | " << e.nombres << " " << e.apellidos << endl;

        ifstream g("Notas.bin", ios::binary);
        structNotas n;
        bool hay = false;

        while (g.read((char*)&n, sizeof(n))) {
            if (strcmp(n.ci, e.ci) == 0) {
                cout << "   " << n.materia << ": " << n.nota << endl;
                hay = true;
            }
        }

        if (!hay) {
            cout << "   sin notas" << endl;
        }
    }
}

int main() {
    int op;

    do {
        cout << "\n1. Ingreso de datos estudiantes" << endl;
        cout << "2. Ingreso de materias y notas" << endl;
        cout << "3. Reporte de estudiantes y notas" << endl;
        cout << "4. Salir" << endl;
        cout << "Opcion: ";
        cin >> op;
        cin.ignore(1000, '\n');

        if (op == 1) ingresar_est();
        else if (op == 2) ingresar_nota();
        else if (op == 3) reporte();
    } while (op != 4);

    return 0;
}