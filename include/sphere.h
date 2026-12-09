#pragma once
#include "solid.h"

class Sphere final: public Solid {
private:
    double radius_;
public:
    Sphere();
    explicit Sphere(double radius);
    ~Sphere() override = default;

    double radius() const;
    double volume() const override;
    void print(std::ostream &os) const override;
    void read(std::istream &is) override;
    Sphere* clone() const override;
};
