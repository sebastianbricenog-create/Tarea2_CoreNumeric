#include "CoreNumeric.h"
#include <vector>
#include <iostream>
#include <string>

using namespace std;

struct Coordenadas {
    double x, y;
    Coordenadas operator+(const Coordenadas& o) const { return {x + o.x, y + o.y}; }
    Coordenadas operator/(size_t n) const { return {x / (double)n, y / (double)n}; }
};

ostream& operator<<(ostream& os, const Coordenadas& c) {
    os << "(" << c.x << "," << c.y << ")";
    return os;
}

int main() {
    vector<int> v1 = {10, 20, 30};
    vector<Coordenadas> v2 = {{1.2, 2.3}, {3.4, 4.5}};

    cout << "Suma int: " << core_numeric::sum(v1) << endl;
    cout << "Media Coordenadas: " << core_numeric::mean(v2) << endl;
    cout << "Varianza Variadica: " << core_numeric::variance_variadic(1, 2, 3, 4, 5) << endl;

    /* CASOS DE PRUEBA DE CONCEPTS (Si se descomentan, el código no compila):

       1. No es iterable:
       int num = 10;
       // core_numeric::sum(num);

       2. No soporta division (para el mean):
       vector<string> v3 = {"a", "b"};
       // core_numeric::mean(v3);
    */

    return 0;
}