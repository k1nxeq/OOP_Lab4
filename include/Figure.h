#ifndef FIGURE_H
#define FIGURE_H

#include "Point.h"
#include <memory>
#include <vector>

template <Scalar T>
class Figure {
public:
    virtual ~Figure() = default;

    virtual Point<T> center() const = 0;
    virtual std::vector<Point<T>> vertices() const = 0;
    virtual T area() const = 0;

    virtual explicit operator double() const {
        return static_cast<double>(area());
    }

    virtual std::unique_ptr<Figure<T>> clone() const = 0;

    bool operator==(const Figure<T>& other) const {
        return std::abs(this->area() - other.area()) < static_cast<T>(1e-6);
    }

    bool operator!=(const Figure<T>& other) const {
        return !(*this == other);
    }
};

#endif // FIGURE_H