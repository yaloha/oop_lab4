#pragma once
#include <iosfwd>

class Solid {

protected:
    Solid(const Solid&) = default;
    Solid& operator=(const Solid&) = default;
    Solid(Solid&&) = default;
    Solid& operator=(Solid&&) = default;

public:
    static constexpr double eps = 1e-6;

    Solid() = default;
    virtual ~Solid() = default;

    virtual double volume() const = 0;
    virtual void print(std::ostream &os) const = 0;
    virtual void read(std::istream &is) = 0;
    virtual Solid* clone() const = 0;

    bool operator== (const Solid& other) const;

    explicit operator double() const;
};

inline std::ostream& operator<<(std::ostream &os, const Solid &solid) {
    solid.print(os);
    return os;
}

inline std::istream& operator>>(std::istream &is, Solid &solid) {
    solid.read(is);
    return is;
}


