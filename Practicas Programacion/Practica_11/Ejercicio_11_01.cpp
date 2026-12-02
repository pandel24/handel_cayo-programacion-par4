// Materia: Programación I, Paralelo 4
// Autor: Handel Marcelo Cayo Portillo
// Fecha creación: 30/10/2026
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <string>
using namespace std;
struct jugadores
{
    string name;
    int nivel;
    int expe;
};
jugadores juga1;
void juga()
{
    cin >> juga1.name;
    cin >> juga1.nivel;
    cin >> juga1.expe;
}
void jugani(string name)
{
    if (juga1.expe >= 100)
    {
        juga1.nivel = juga1.nivel + 1;
        juga1.expe = 0;
    }
    cout << juga1.name << endl;
    cout << juga1.nivel << endl;
    cout << juga1.expe << endl;
}
int main()
{
    juga();
    jugani(juga1.name);
}