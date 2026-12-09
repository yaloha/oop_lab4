#include "solid.h"
#include <cmath>

bool Solid::operator==(const Solid &other) const {
    return std::abs(volume() - other.volume()) < eps;
}

Solid::operator double() const {
    return volume();
}