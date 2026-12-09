#include "solid_set.h"

#include <ostream>
#include <stdexcept>

SolidSet::SolidSet() : data_(nullptr), size_(0), capacity_(0) {}

SolidSet::~SolidSet() {
    for (size_t i = 0; i < size_; ++i)
        delete data_[i];
    delete[] data_;
}

bool SolidSet::add(Solid* solid) {
    if (solid == nullptr)
        return false;

    if (size_ == capacity_) {
        const size_t new_capacity = capacity_ ? capacity_ * 2 : 2;
        Solid** new_data = new Solid*[new_capacity];

        for (size_t i = 0; i < size_; ++i)
            new_data[i] = data_[i];

        delete[] data_;
        data_ = new_data;
        capacity_ = new_capacity;
    }

    data_[size_++] = solid;
    return true;
}

SolidSet& SolidSet::operator+=(Solid* solid) {
    add(solid);
    return *this;
}

size_t SolidSet::size() const noexcept {
    return size_;
}

bool SolidSet::empty() const noexcept {
    return size_ == 0;
}

const Solid& SolidSet::operator[](size_t idx) const {
    if (idx >= size_)
        throw std::out_of_range("SolidSet: index out of range");
    return *data_[idx];
}

double SolidSet::total_volume() const {
    double sum = 0.0;
    for (size_t i = 0; i < size_; ++i)
        sum += data_[i]->volume();
    return sum;
}

SolidSet::SolidSet(const SolidSet& other)
    : data_(other.capacity_ ? new Solid*[other.capacity_] : nullptr),
      size_(other.size_),
      capacity_(other.capacity_) {
    for (size_t i = 0; i < size_; ++i)
        data_[i] = other.data_[i]->clone();
}

SolidSet::SolidSet(SolidSet&& other) noexcept
    : data_(std::exchange(other.data_, nullptr)),
      size_(std::exchange(other.size_, 0)),
      capacity_(std::exchange(other.capacity_, 0)) {}

SolidSet& SolidSet::operator=(SolidSet other) {
    swap(other);
    return *this;
}

std::ostream& operator<<(std::ostream& os, const SolidSet& set) {
    for (size_t i = 0; i < set.size_; ++i)
        os << *set.data_[i];
    return os;
}

