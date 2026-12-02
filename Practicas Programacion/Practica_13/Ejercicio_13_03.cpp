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

struct Pizza {
    int codigo;
    char nombre[30];
    char tipo[15];
    char tam[15];
    double precio;
    int vendidas;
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

string limpiar(string s) {
    string r = "";
    for (int i = 0; i < s.size(); i++) {
        if (s[i] != ' ' && s[i] != '\r' && s[i] != '\t') {
            r += (char)toupper(s[i]);
        }
    }
    return r;
}

bool tam_valido(char *t) {
    return strcmp(t, "XS") == 0 || strcmp(t, "MEDIANA") == 0 || strcmp(t, "GRANDE") == 0
        || strcmp(t, "FAMILIAR") == 0 || strcmp(t, "INTERMINABLE") == 0;
}

double precio_final(Pizza &p) {
    if (strcmp(p.tipo, "ESPECIAL") == 0) {
        return p.precio * 1.1;
    }
    return p.precio;
}

void cargar(vector<Pizza> &v) {
    v.clear();
    ifstream f("PRODUCTO.BIN", ios::binary);
    Pizza p;
    while (f.read((char*)&p, sizeof(p))) {
        v.push_back(p);
    }
}

void guardar(vector<Pizza> &v) {
    ofstream f("PRODUCTO.BIN", ios::binary);
    for (int i = 0; i < v.size(); i++) {
        f.write((char*)&v[i], sizeof(Pizza));
    }
}

int buscar_pos(vector<Pizza> &v, int cod) {
    for (int i = 0; i < v.size(); i++) {
        if (v[i].codigo == cod) return i;
    }
    return -1;
}

void adicionar() {
    vector<Pizza> v;
    cargar(v);
    Pizza p;

    cout << "Codigo: ";
    cin >> p.codigo;

    if (buscar_pos(v, p.codigo) != -1) {
        cout << "Ya existe una pizza con ese codigo" << endl;
        return;
    }

    cin.ignore(1000, '\n');
    cout << "Nombre: ";
    leer(p.nombre, 30);
    mayus(p.nombre);

    do {
        cout << "Tipo (TRADICIONAL / ESPECIAL): ";
        leer(p.tipo, 15);
        mayus(p.tipo);
    } while (strcmp(p.tipo, "TRADICIONAL") != 0 && strcmp(p.tipo, "ESPECIAL") != 0);

    do {
        cout << "Tamaño (XS, MEDIANA, GRANDE, FAMILIAR, INTERMINABLE): ";
        leer(p.tam, 15);
        mayus(p.tam);
    } while (!tam_valido(p.tam));

    cout << "Precio base en Bs (el de la tradicional): ";
    cin >> p.precio;
    p.vendidas = 0;

    v.push_back(p);
    guardar(v);
    cout << "Pizza guardada" << endl;
}

void listado() {
    vector<Pizza> v;
    cargar(v);

    if (v.size() == 0) {
        cout << "No hay pizzas registradas" << endl;
        return;
    }

    cout << fixed << setprecision(2);
    cout << "\nLISTADO DE PIZZAS" << endl;
    cout << left << setw(8) << "CODIGO" << setw(15) << "NOMBRE" << setw(14) << "TIPO"
         << setw(14) << "TAMANO" << setw(10) << "PRECIO" << setw(10) << "CANTIDAD" << "TOTAL" << endl;

    for (int i = 0; i < v.size(); i++) {
        double pf = precio_final(v[i]);
        cout << left << setw(8) << v[i].codigo << setw(15) << v[i].nombre << setw(14) << v[i].tipo
             << setw(14) << v[i].tam << setw(10) << pf << setw(10) << v[i].vendidas
             << pf * v[i].vendidas << endl;
    }
}

void modificar() {
    vector<Pizza> v;
    cargar(v);
    int cod;
    double nuevo;

    cout << "Codigo de la pizza: ";
    cin >> cod;

    int pos = buscar_pos(v, cod);
    if (pos == -1) {
        cout << "No existe una pizza con ese codigo" << endl;
        return;
    }

    cout << "Precio base actual: " << v[pos].precio << endl;
    cout << "Nuevo precio base: ";
    cin >> nuevo;

    if (nuevo <= 0) {
        cout << "Precio invalido" << endl;
        return;
    }

    v[pos].precio = nuevo;
    guardar(v);
    cout << "Precio actualizado" << endl;
}

void eliminar() {
    vector<Pizza> v;
    cargar(v);
    int cod;

    cout << "Codigo de la pizza a eliminar: ";
    cin >> cod;

    int pos = buscar_pos(v, cod);
    if (pos == -1) {
        cout << "No existe una pizza con ese codigo" << endl;
        return;
    }

    v.erase(v.begin() + pos);
    guardar(v);
    cout << "Pizza eliminada" << endl;
}

void ventas() {
    ifstream f("VENTAS.TXT");

    if (!f) {
        cout << "No se pudo abrir VENTAS.TXT" << endl;
        return;
    }

    vector<Pizza> v;
    cargar(v);
    for (int i = 0; i < v.size(); i++) {
        v[i].vendidas = 0;
    }

    string lin, ci, cod, tam, cant;
    int ok = 0;

    while (getline(f, lin)) {
        if (lin.size() == 0) continue;

        istringstream ss(lin);
        getline(ss, ci, ';');
        getline(ss, cod, ';');
        getline(ss, tam, ';');
        getline(ss, cant, ';');

        cod = limpiar(cod);
        tam = limpiar(tam);
        cant = limpiar(cant);

        if (cod.size() == 0 || cant.size() == 0) continue;

        int c = stoi(cod);
        int pos = buscar_pos(v, c);

        if (pos == -1) {
            cout << "El codigo " << c << " no existe, linea ignorada" << endl;
        } else if (tam != v[pos].tam) {
            cout << "El tamaño no coincide con el codigo " << c << ", linea ignorada" << endl;
        } else {
            v[pos].vendidas += stoi(cant);
            ok++;
        }
    }
    f.close();

    guardar(v);
    cout << ok << " ventas registradas" << endl;
}

int main() {
    int op;

    do {
        cout << "\nMENU PIZZERIA ELIS" << endl;
        cout << "1. Adicionar pizza" << endl;
        cout << "2. Listado de pizzas" << endl;
        cout << "3. Modificar el precio de la pizza" << endl;
        cout << "4. Eliminar una pizza" << endl;
        cout << "5. Adicionar venta de pizzas" << endl;
        cout << "6. Salir" << endl;
        cout << "Opcion: ";
        cin >> op;

        if (op == 1) adicionar();
        else if (op == 2) listado();
        else if (op == 3) modificar();
        else if (op == 4) eliminar();
        else if (op == 5) ventas();
    } while (op != 6);

    return 0;
}