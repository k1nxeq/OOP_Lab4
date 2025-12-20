#include <iostream>
#include <memory>
#include <vector>
#include "../include/Figure.h"
#include "../include/Hexagon.h"
#include "../include/Octagon.h"
#include "../include/Triangle.h"
#include "../include/Array.h"
#include "../include/GeometryUtils.h"

int main() {
    std::cout << "--- Testing Array with base type Figure<double>* ---\n";
    Array<std::unique_ptr<Figure<double>>> array_base;
    array_base.push_back(std::make_unique<Hexagon<double>>(Point<double>(0, 0), 5.0));
    array_base.push_back(std::make_unique<Triangle<double>>(Point<double>(1, 1), 3.0));
    array_base.push_back(std::make_unique<Octagon<double>>(Point<double>(2, 2), 4.0));

    for (size_t i = 0; i < array_base.size(); ++i) {
        std::cout << "Figure " << i << ":\n";
        print_figure_info(array_base[i]);
    }

    std::cout << "\n--- Testing Array with derived type Hexagon<double> ---\n";
    Array<Hexagon<double>> array_derived;
    array_derived.push_back(Hexagon<double>(Point<double>(0, 0), 1.5));
    array_derived.push_back(Hexagon<double>(Point<double>(1, 1), 2.0));
    array_derived.push_back(Hexagon<double>(Point<double>(2, 2), 1.0));

    for (size_t i = 0; i < array_derived.size(); ++i) {
        std::cout << "Hexagon " << i << ":\n";
        auto c = array_derived[i].center();
        std::cout << "  Center: (" << c.x << ", " << c.y << ")\n";
        std::cout << "  Area: " << array_derived[i].area() << "\n\n";
    }

    std::cout << "\n--- Interactive Program ---\n";
    Array<std::shared_ptr<Figure<double>>> figures;

    int num_figures;
    std::cout << "How many figures to create? ";
    std::cin >> num_figures;

    for (int i = 0; i < num_figures; ++i) {
        try {
            auto fig = create_figure_from_input<double>();
            figures.push_back(std::shared_ptr<Figure<double>>(std::move(fig)));
            std::cout << "Figure added successfully.\n";
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }

    std::cout << "\n--- All Figures ---\n";
    for (size_t i = 0; i < figures.size(); ++i) {
        std::cout << "Figure " << i << ":\n";
        print_figure_info(figures[i]);
    }

    double total_area = 0.0;
    for (size_t i = 0; i < figures.size(); ++i) {
        total_area += figures[i]->area();
    }
    std::cout << "Total area: " << total_area << "\n";

    int idx;
    std::cout << "\nEnter index to remove (0-" << figures.size()-1 << "): ";
    std::cin >> idx;

    if (idx >= 0 && static_cast<size_t>(idx) < figures.size()) {
        figures.erase(idx);
        std::cout << "Removed. New size: " << figures.size() << "\n";
    } else {
        std::cout << "Invalid index.\n";
    }

    std::cout << "\n--- After removal ---\n";
    for (size_t i = 0; i < figures.size(); ++i) {
        std::cout << "Figure " << i << ":\n";
        print_figure_info(figures[i]);
    }

    return 0;
}