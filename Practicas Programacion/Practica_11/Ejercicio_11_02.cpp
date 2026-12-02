// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 30/10/2026
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <string>
using namespace std;
struct dabanco
{
    string titu;
    int nume;
    double sald = 100;
};
dabanco cuen1;
void reti(dabanco cuen1, int monto)
{
    if (monto <= cuen1.sald)
    {
        cuen1.sald = cuen1.sald - monto;
    }
    cout << cuen1.sald << endl;
}
void depo(dabanco cuen1, int monto)
{
    cuen1.sald = cuen1.sald + monto;
    cout << cuen1.sald;
}
int main()
{
    reti(cuen1, 100);
    depo(cuen1, 70);
}