#pragma once
#include "solid.h"


class Cube final: public Solid {

private:
    double side_;

public:
    Cube();
    explicit Cube(double side);
    ~Cube() override = default;

    double side() const;
    double volume() const override;
    void print(std::ostream &os) const override;
    void read(std::istream &is) override;
    Cube* clone() const override;
};