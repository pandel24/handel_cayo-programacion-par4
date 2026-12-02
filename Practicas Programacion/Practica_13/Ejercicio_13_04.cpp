// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 20/11/2026

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cstring>
#include <cctype>
#include <iomanip>
using namespace std;

struct Estudiante {
    char ci[15];
    char nombres[30];
    char apellidos[30];
    char materia[30];
    int paralelo;
};

struct Nota {
    char ci[15];
    char materia[30];
    int paralelo;
    double nota;
    double peso;
};

void leer(char *dest, int tam) {
    cin.getline(dest, tam);
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

void mayus(char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        s[i] = toupper(s[i]);
    }
}

string recortar(string s) {
    int i = 0;
    int j = (int)s.size() - 1;
    while (i <= j && (s[i] == ' ' || s[i] == '\r' || s[i] == '\t')) i++;
    while (j >= i && (s[j] == ' ' || s[j] == '\r' || s[j] == '\t')) j--;
    return s.substr(i, j - i + 1);
}

void copiar(char *dest, string s, int tam) {
    strncpy(dest, s.c_str(), tam - 1);
    dest[tam - 1] = '\0';
}

bool existe(char *ci, char *mat, int par) {
    ifstream f("ESTUDIANTES.BIN", ios::binary);
    Estudiante e;
    while (f.read((char*)&e, sizeof(e))) {
        if (strcmp(e.ci, ci) == 0 && strcmp(e.materia, mat) == 0 && e.paralelo == par) {
            return true;
        }
    }
    return false;
}

void adicionar() {
    Estudiante e;

    cout << "Carnet de identidad: ";
    leer(e.ci, 15);
    cout << "Nombres: ";
    leer(e.nombres, 30);
    cout << "Apellidos: ";
    leer(e.apellidos, 30);
    cout << "Materia: ";
    leer(e.materia, 30);
    cout << "Paralelo: ";
    cin >> e.paralelo;
    cin.ignore(1000, '\n');

    mayus(e.nombres);
    mayus(e.apellidos);
    mayus(e.materia);

    if (existe(e.ci, e.materia, e.paralelo)) {
        cout << "Ese estudiante ya esta en esa materia y paralelo" << endl;
        return;
    }

    ofstream f("ESTUDIANTES.BIN", ios::binary | ios::app);
    f.write((char*)&e, sizeof(e));
    f.close();

    cout << "Estudiante guardado" << endl;
}

void listado() {
    ifstream f("ESTUDIANTES.BIN", ios::binary);

    if (!f) {
        cout << "No hay estudiantes registrados" << endl;
        return;
    }

    Estudiante e;
    double suma = 0;
    int cont = 0;

    cout << fixed << setprecision(1);
    cout << "\n" << left << setw(10) << "CARNET" << setw(14) << "NOMBRES" << setw(14) << "APELLIDOS"
         << setw(18) << "MATERIA" << setw(10) << "PARALELO" << setw(20) << "NOTA HABILITACION"
         << "ESTADO" << endl;

    while (f.read((char*)&e, sizeof(e))) {
        ifstream g("NOTAS.BIN", ios::binary);
        Nota n;
        double hab = 0;
        int cant = 0;
        bool menor = false;

        while (g.read((char*)&n, sizeof(n))) {
            if (strcmp(n.ci, e.ci) == 0 && strcmp(n.materia, e.materia) == 0 && n.paralelo == e.paralelo) {
                hab += n.nota * n.peso / 100;
                if (n.nota < 60) menor = true;
                cant++;
            }
        }

        cout << left << setw(10) << e.ci << setw(14) << e.nombres << setw(14) << e.apellidos
             << setw(18) << e.materia << setw(10) << e.paralelo;

        if (cant == 0) {
            cout << setw(20) << "-" << "SIN NOTAS" << endl;
        } else {
            cout << setw(20) << hab;
            if (menor) {
                cout << "NO HABILITADO, TIENE UNA NOTA MENOR A 60" << endl;
            } else {
                cout << "HABILITADO" << endl;
            }
            suma += hab;
            cont++;
        }
    }

    if (cont > 0) {
        cout << "\nPromedio de notas de habilitacion: " << suma / cont << endl;
    }
}

void eliminar() {
    char ci[15];
    cout << "Carnet del estudiante a eliminar: ";
    leer(ci, 15);

    vector<Estudiante> v;
    ifstream f("ESTUDIANTES.BIN", ios::binary);
    Estudiante e;
    while (f.read((char*)&e, sizeof(e))) {
        v.push_back(e);
    }
    f.close();

    ofstream g("ESTUDIANTES.BIN", ios::binary);
    int borrados = 0;
    for (int i = 0; i < v.size(); i++) {
        if (strcmp(v[i].ci, ci) == 0) {
            borrados++;
        } else {
            g.write((char*)&v[i], sizeof(Estudiante));
        }
    }
    g.close();

    if (borrados == 0) {
        cout << "No existe un estudiante con ese carnet" << endl;
    } else {
        cout << "Estudiante eliminado" << endl;
    }
}

void adicionar_notas() {
    ifstream f("NOTAS.TXT");

    if (!f) {
        cout << "No se pudo abrir NOTAS.TXT" << endl;
        return;
    }

    ofstream g("NOTAS.BIN", ios::binary);
    string lin, a, b, c, d, p;
    int ok = 0;

    while (getline(f, lin)) {
        if (recortar(lin).size() == 0) continue;

        istringstream ss(lin);
        getline(ss, a, ';');
        getline(ss, b, ';');
        getline(ss, c, ';');
        getline(ss, d, ';');
        getline(ss, p, ';');

        Nota n;
        copiar(n.ci, recortar(a), 15);
        copiar(n.materia, recortar(b), 30);
        mayus(n.materia);
        n.paralelo = stoi(recortar(c));
        n.nota = stod(recortar(d));
        n.peso = stod(recortar(p));

        if (!existe(n.ci, n.materia, n.paralelo)) {
            cout << "El carnet " << n.ci << " no esta en " << n.materia << " paralelo " << n.paralelo
                 << ", linea ignorada" << endl;
            continue;
        }

        g.write((char*)&n, sizeof(n));
        ok++;
    }

    f.close();
    g.close();

    cout << ok << " notas registradas" << endl;
}

int main() {
    int op;

    do {
        cout << "\nMENU NOTAS UCB" << endl;
        cout << "1. Adicionar estudiante" << endl;
        cout << "2. Listado de estudiantes habilitados" << endl;
        cout << "3. Eliminar un estudiante" << endl;
        cout << "4. Adicionar notas habilitacion" << endl;
        cout << "5. Salir" << endl;
        cout << "Opcion: ";
        cin >> op;
        cin.ignore(1000, '\n');

        if (op == 1) adicionar();
        else if (op == 2) listado();
        else if (op == 3) eliminar();
        else if (op == 4) adicionar_notas();
    } while (op != 5);

    return 0;
}