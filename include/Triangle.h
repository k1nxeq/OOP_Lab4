#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "Figure.h"
#include <memory>
#include <vector>
#include <cmath>
#include <stdexcept>

template<Scalar T>
class Triangle : public Figure<T> {
private:
    Point<T> center_point;
    T radius;
    std::vector<std::unique_ptr<Point<T>>> vertices_vec;

public:
    Triangle(Point<T> c, T r) : center_point(c), radius(r) {
        if (r < T{}) throw std::invalid_argument("Radius must be positive");

        for (int i = 0; i < 3; ++i) {
            T angle_rad = M_PI / 3 * (2 * i);
            T x = center_point.x + radius * std::cos(angle_rad);
            T y = center_point.y + radius * std::sin(angle_rad);
            vertices_vec.push_back(std::make_unique<Point<T>>(x, y));
        }
    }

    Point<T> center() const override {
        return center_point;
    }

    std::vector<Point<T>> vertices() const override {
        std::vector<Point<T>> result;
        for (const auto& ptr : vertices_vec) {
            result.emplace_back(ptr->x, ptr->y);
        }
        return result;
    }

    T area() const override {
        return static_cast<T>(3 * std::sqrt(3) / 4) * radius * radius;
    }

    std::unique_ptr<Figure<T>> clone() const override {
        return std::make_unique<Triangle<T>>(center_point, radius);
    }
};

#endif // TRIANGLE_H