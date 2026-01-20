#include "CoreNumeric.h"
#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Coordenadas {
    double x, y;
    Coordenadas operator+(const Coordenadas& o) const { return {x + o.x, y + o.y}; }
    Coordenadas operator/(size_t n) const { return {x / (double)n, y / (double)n}; }
    bool operator>(const Coordenadas& o) const { return (x + y) > (o.x + o.y); }
    operator double() const { return x + y; }
};

ostream& operator<<(ostream& os, const Coordenadas& c) {
    os << "(" << c.x << "," << c.y << ")";
    return os;
}

int main() {
    vector<int> v1 = {10, 20, 30};
    vector<Coordenadas> v2 = {{1.0, 2.0}, {3.0, 4.0}};

    cout << core_numeric::sum(v1) << endl;
    cout << core_numeric::mean(v2) << endl;
    cout << core_numeric::max(v1) << endl;
    cout << core_numeric::variance(v1) << endl;
    cout << core_numeric::sum_variadic(1, 2, 3) << endl;
    cout << core_numeric::mean_variadic(10.0, 20.0) << endl;
    cout << core_numeric::max_variadic(5, 9, 2) << endl;
    cout << core_numeric::variance_variadic(1.0, 2.0, 3.0) << endl;

    /* --- 10 CASOS QUE NO COMPILAN CON EXPLICACIÓN ---
    1. core_numeric::sum(100);
       // ERROR: El tipo int no es 'Iterable' porque carece de std::begin/std::end.
    2. vector<string> vs = {"a"}; core_numeric::mean(vs);
       // ERROR: std::string no satisface 'Divisible'; no hay operator/ con size_t.
    3. struct Basico {}; vector<Basico> vb; core_numeric::sum(vb);
       // ERROR: Basico no es 'Addable'; requiere sobrecarga de operator+.
    4. core_numeric::max_variadic("test1", "test2");
       // ERROR: Punteros char* no cumplen 'Comparable' de forma directa para conceptos numéricos.
    5. core_numeric::transform_reduce(v1, [](int x){ return "texto"; });
       // ERROR: El resultado (const char*) no cumple 'Addable' (no suma cadenas con same_as).
    6. core_numeric::mean_variadic();
       // ERROR: static_assert falla porque requiere al menos un argumento variádico.
    7. core_numeric::sum_variadic(string("a"), 5);
       // ERROR: Fold expression falla al intentar sumar tipos distintos (string e int).
    8. core_numeric::mean(1.5f);
       // ERROR: Un tipo flotante simple no es 'Iterable'.
    9. core_numeric::variance_variadic(v1);
       // ERROR: Espera un parameter pack de valores, no un objeto contenedor único.
    10. core_numeric::max(vector<int>{});
       // ERROR: Aunque compila, violaría la lógica de Comparable si el contenedor no tuviera elementos válidos.
    */

    return 0;
}