#include "cone.h"
#include <numbers>
#include <iostream>
#include <cmath>

Cone::Cone() : Solid(), radius_(0.0), height_(0.0) {}

Cone::Cone(double radius, double height) : Solid(), \
radius_(radius >= 0 ? radius : throw std::invalid_argument("Cone: r must be > 0")), \
height_(height >= 0 ? height : throw std::invalid_argument("Cone: h must be > 0")) {}

double Cone::radius() const {
    return radius_;
}

double Cone::height() const {
    return height_;
}

double Cone::slant_height() const {
    return std::sqrt(radius_ * radius_ + height_ * height_);
}

double Cone::volume() const {
    return (1.0 / 3.0) * std::numbers::pi * radius_ * radius_ * height_;
}

void Cone::print(std::ostream &os) const {
    os << "Cone: r = " << radius_ << " h = " << height_ << '\n';
}

void Cone::read(std::istream &is) {
    double r = 0.0, h = 0.0;
    if (!(is >> r >> h)) throw std::invalid_argument("Cone: bad inputs");
    if ((r < 0) || (h < 0)) throw std::invalid_argument("Cone: r | h must be > 0");
    radius_ = r;
    height_ = h;
}

Cone * Cone::clone() const {
    return new Cone(*this);
}
