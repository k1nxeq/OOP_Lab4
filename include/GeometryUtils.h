#ifndef GEOMETRY_UTILS_H
#define GEOMETRY_UTILS_H

#include "Figure.h"
#include "Hexagon.h"
#include "Octagon.h"
#include "Triangle.h"
#include <iostream>
#include <memory>
#include <string>

template<Scalar T>
std::unique_ptr<Figure<T>> create_figure_from_input() {
    std::string type;
    std::cout << "Enter figure type (hexagon/octagon/triangle): ";
    std::cin >> type;

    Point<T> center;
    T radius;
    std::cout << "Enter center (x y): ";
    std::cin >> center.x >> center.y;
    std::cout << "Enter radius: ";
    std::cin >> radius;

    if (type == "hexagon") {
        return std::make_unique<Hexagon<T>>(center, radius);
    } else if (type == "octagon") {
        return std::make_unique<Octagon<T>>(center, radius);
    } else if (type == "triangle") {
        return std::make_unique<Triangle<T>>(center, radius);
    } else {
        throw std::runtime_error("Unknown figure type");
    }
}

// Перегрузка для unique_ptr
template<Scalar T>
void print_figure_info(const std::unique_ptr<Figure<T>>& fig) {
    if (!fig) return;

    std::cout << "Figure Info:\n";
    auto c = fig->center();
    std::cout << "  Center: (" << c.x << ", " << c.y << ")\n";

    auto verts = fig->vertices();
    std::cout << "  Vertices: ";
    for (const auto& v : verts) {
        std::cout << "(" << v.x << ", " << v.y << ") ";
    }
    std::cout << "\n";

    T area_val = fig->area();
    std::cout << "  Area: " << area_val << "\n";
    std::cout << "  Area (double): " << static_cast<double>(*fig) << "\n\n";
}

// Перегрузка для shared_ptr
template<Scalar T>
void print_figure_info(const std::shared_ptr<Figure<T>>& fig) {
    if (!fig) return;

    std::cout << "Figure Info:\n";
    auto c = fig->center();
    std::cout << "  Center: (" << c.x << ", " << c.y << ")\n";

    auto verts = fig->vertices();
    std::cout << "  Vertices: ";
    for (const auto& v : verts) {
        std::cout << "(" << v.x << ", " << v.y << ") ";
    }
    std::cout << "\n";

    T area_val = fig->area();
    std::cout << "  Area: " << area_val << "\n";
    std::cout << "  Area (double): " << static_cast<double>(*fig) << "\n\n";
}

#endif // GEOMETRY_UTILS_H