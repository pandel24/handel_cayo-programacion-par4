// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 20/11/2026

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

struct Producto {
    int codigo;
    char nombre[30];
    int cant_ini;
    double precio;
    int vendida;
};

void cargar(vector<Producto> &v) {
    v.clear();
    ifstream f("PRODUCTOS.BIN", ios::binary);
    Producto p;
    while (f.read((char*)&p, sizeof(p))) {
        v.push_back(p);
    }
}

void guardar(vector<Producto> &v) {
    ofstream f("PRODUCTOS.BIN", ios::binary);
    for (int i = 0; i < v.size(); i++) {
        f.write((char*)&v[i], sizeof(Producto));
    }
}

int buscar_pos(vector<Producto> &v, int cod) {
    for (int i = 0; i < v.size(); i++) {
        if (v[i].codigo == cod) return i;
    }
    return -1;
}

void adicionar() {
    vector<Producto> v;
    cargar(v);
    Producto p;

    cout << "Codigo: ";
    cin >> p.codigo;

    if (buscar_pos(v, p.codigo) != -1) {
        cout << "Ya existe un producto con ese codigo" << endl;
        return;
    }

    cin.ignore(1000, '\n');
    cout << "Nombre: ";
    cin.getline(p.nombre, 30);
    cout << "Cantidad inicial: ";
    cin >> p.cant_ini;
    cout << "Precio unitario: ";
    cin >> p.precio;
    p.vendida = 0;

    v.push_back(p);
    guardar(v);
    cout << "Producto guardado" << endl;
}

void listado() {
    vector<Producto> v;
    cargar(v);

    if (v.size() == 0) {
        cout << "No hay productos registrados" << endl;
        return;
    }

    cout << fixed << setprecision(2);
    cout << "\n" << left << setw(8) << "CODIGO" << setw(20) << "NOMBRE PRODUCTO"
         << setw(18) << "CANTIDAD INICIAL" << setw(10) << "PRECIO"
         << setw(18) << "CANTIDAD VENDIDA" << "TOTAL" << endl;

    for (int i = 0; i < v.size(); i++) {
        double tot = v[i].vendida * v[i].precio;
        cout << left << setw(8) << v[i].codigo << setw(20) << v[i].nombre
             << setw(18) << v[i].cant_ini << setw(10) << v[i].precio
             << setw(18) << v[i].vendida << tot << endl;
    }
}

void buscar() {
    vector<Producto> v;
    cargar(v);
    int cod;

    cout << "Codigo a buscar: ";
    cin >> cod;

    int pos = buscar_pos(v, cod);
    if (pos == -1) {
        cout << "No existe un producto con ese codigo" << endl;
        return;
    }

    cout << "Codigo: " << v[pos].codigo << endl;
    cout << "Nombre: " << v[pos].nombre << endl;
    cout << "Cantidad inicial: " << v[pos].cant_ini << endl;
    cout << "Precio: " << v[pos].precio << endl;
    cout << "Cantidad vendida: " << v[pos].vendida << endl;
}

void modificar() {
    vector<Producto> v;
    cargar(v);
    int cod;

    cout << "Codigo del producto a modificar: ";
    cin >> cod;

    int pos = buscar_pos(v, cod);
    if (pos == -1) {
        cout << "No existe un producto con ese codigo" << endl;
        return;
    }

    cin.ignore(1000, '\n');
    cout << "Nuevo nombre: ";
    cin.getline(v[pos].nombre, 30);
    cout << "Nueva cantidad inicial: ";
    cin >> v[pos].cant_ini;
    cout << "Nuevo precio unitario: ";
    cin >> v[pos].precio;

    guardar(v);
    cout << "Producto modificado" << endl;
}

void ventas() {
    ifstream f("VENTAS.txt");

    if (!f) {
        cout << "No se pudo abrir VENTAS.txt" << endl;
        return;
    }

    vector<Producto> v;
    cargar(v);
    for (int i = 0; i < v.size(); i++) {
        v[i].vendida = 0;
    }

    string lin, ci, nom, cod, cant;
    int ok = 0;

    while (getline(f, lin)) {
        if (lin.size() == 0) continue;

        istringstream ss(lin);
        getline(ss, ci, ';');
        getline(ss, nom, ';');
        getline(ss, cod, ';');
        getline(ss, cant, ';');

        if (cod.size() == 0 || cant.size() == 0) continue;

        int c = stoi(cod);
        int pos = buscar_pos(v, c);

        if (pos == -1) {
            cout << "El codigo " << c << " no existe, linea ignorada" << endl;
        } else {
            v[pos].vendida += stoi(cant);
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
        cout << "\nMENU FARMACIAS CHAVEZ" << endl;
        cout << "1. Adicionar producto" << endl;
        cout << "2. Listado de productos" << endl;
        cout << "3. Buscar un producto por codigo" << endl;
        cout << "4. Modificar un producto" << endl;
        cout << "5. Adicionar ventas del producto" << endl;
        cout << "6. Salir" << endl;
        cout << "Opcion: ";
        cin >> op;

        if (op == 1) adicionar();
        else if (op == 2) listado();
        else if (op == 3) buscar();
        else if (op == 4) modificar();
        else if (op == 5) ventas();
    } while (op != 6);

    return 0;
}