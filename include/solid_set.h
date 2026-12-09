#pragma once
#include <cstddef>
#include <iosfwd>
#include <utility>
#include "solid.h"

class SolidSet final{
    Solid** data_;
    size_t size_;
    size_t capacity_;

private:
    inline void swap(SolidSet& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

public:
    SolidSet();
    ~SolidSet();

    SolidSet(const SolidSet& other);
    SolidSet(SolidSet&& other) noexcept;
    SolidSet& operator=(SolidSet other);

    bool add(Solid* solid);
    SolidSet& operator+=(Solid* solid);

    size_t size() const noexcept;
    bool empty() const noexcept;

    const Solid& operator[](size_t idx) const;

    double total_volume() const;

    friend std::ostream& operator<<(std::ostream& os, const SolidSet& set);
};

