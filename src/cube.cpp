#include "cube.h"
#include <iostream>

Cube::Cube() : Solid(), side_(0) {}

Cube::Cube(double side) : Solid(), side_(side >= 0 ? side : throw std::invalid_argument("Cube: side must be > 0")) {
}

double Cube::side() const {
    return side_;
}

double Cube::volume() const {
    return side_ * side_ * side_;
}

void Cube::print(std::ostream &os) const {
    os << "Cube: s = " << side_ << '\n';
}

void Cube::read(std::istream &is) {
    double s = 0.0;
    if (!(is >> s)) throw std::invalid_argument("Cube: bad input");
    if (s < 0) throw std::invalid_argument("Cube: side must be > 0");
    side_ = s;
}

Cube* Cube::clone() const {
    return new Cube(*this);
}
