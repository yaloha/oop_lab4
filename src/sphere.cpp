#include "sphere.h"
#include <numbers>
#include <iostream>

Sphere::Sphere() : Solid(), radius_(0.0) {}

Sphere::Sphere(double radius) : Solid(), radius_(radius >= 0 ? radius : throw std::invalid_argument("Sphere: r must be > 0")) {}

double Sphere::radius() const {
    return radius_;
}

double Sphere::volume() const {
    return (4.0 / 3.0) * std::numbers::pi * radius_ * radius_ * radius_;
}

void Sphere::print(std::ostream &os) const {
    os << "Sphere: r = " << radius_ << '\n';
}

void Sphere::read(std::istream &is) {
    double r = 0.0;
    if (!(is >> r)) throw std::invalid_argument("Sphere: bad input");
    if (r < 0) throw std::invalid_argument("Sphere: r must be > 0");
    radius_ = r;
}

Sphere* Sphere::clone() const {
    return new Sphere(*this);
}



