#include "CoreNumeric.h"
#include <vector>
#include <iostream>

using namespace std;

struct Coordenadas {
    double x, y;
    Coordenadas operator+(const Coordenadas& o) const { return {x + o.x, y + o.y}; }
    Coordenadas operator/(size_t n) const { return {x / (double)n, y / (double)n}; }
    bool operator>(const Coordenadas& o) const { return (x + y) > (o.x + o.y); }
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
    cout << "Max Variadic: " << core_numeric::max_variadic(10.5, 50.2, 30.1) << endl;

    return 0;
}