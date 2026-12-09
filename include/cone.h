#pragma once
#include "solid.h"

class Cone final: public Solid {

private:
    double radius_;
    double height_;

public:
    Cone();
    explicit Cone(double radius, double height);
    ~Cone() override = default;

    double radius() const;
    double height() const;
    double slant_height() const;
    double volume() const override;
    void print(std::ostream &os) const override;
    void read(std::istream &is) override;
    Cone* clone() const override;
};