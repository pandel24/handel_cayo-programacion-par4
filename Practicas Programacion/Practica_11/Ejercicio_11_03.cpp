// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 30/10/2026
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <string>
using namespace std;
struct tiempo
{
    int hora;
    int minu;
    int seg;
};
tiempo suma(tiempo t1, tiempo t2)
{
    int aux;
    int aux2;
    tiempo total;
    total.seg = (t1.seg + t2.seg) % 60;
    aux = (t1.seg + t2.seg) / 60;
    total.minu = (t1.minu + t2.minu + aux) % 60;
    aux2 = (t1.minu + t2.minu + aux) / 60;
    total.hora = t1.hora + t2.hora + aux2;
    return total;
}

int main()
{
    tiempo t1, t2, total, resultado;
    cout << "ingrese las horas minutosy segundos";
    cin >> t1.hora >> t1.minu >> t1.seg;
    cout << "ingrese las horas minutosy segundos";
    cin >> t2.hora >> t2.minu >> t2.seg;
    resultado = suma(t1, t2);
    cout << "resultado";
    cout << resultado.hora << " " << resultado.minu << " " << resultado.seg;
}