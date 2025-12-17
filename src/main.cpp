#include "array.hpp"
#include "point.hpp"
#include "octagon.hpp"
#include "square.hpp"
#include "triangle.hpp"

int main() {
    Square square({0, 0}, {2, 0}, {2, 2}, {0, 2});
    Triangle triangle({0, 0}, {3, 0}, {1.5, 2.5});
    Octagon octagon({1, 0}, {3, 0}, {4, 1}, {4, 3}, {3, 4}, {1, 4}, {0, 3}, {0, 1});

    std::cout << "Square: ";
    square.print(std::cout);
    std::cout << "Center: (" << square.getCenter().x << ", " << square.getCenter().y << ") ";
    std::cout << "Area: " << static_cast<double>(square) << std::endl;

    std::cout << "Triangle: ";
    triangle.print(std::cout);
    std::cout << "Center: (" << triangle.getCenter().x << ", " << triangle.getCenter().y << ") ";
    std::cout << "Area: " << static_cast<double>(triangle) << std::endl;

    std::cout << "Octagon: ";
    octagon.print(std::cout);
    std::cout << "Center: (" << octagon.getCenter().x << ", " << octagon.getCenter().y << ") ";
    std::cout << "Area: " << static_cast<double>(octagon) << std::endl << std::endl;

    Array array(3);
    array.addFigure(new Square(square));
    array.addFigure(new Triangle(triangle));
    array.addFigure(new Octagon(octagon));

    array.printFigures();

    std::cout << "Total area: " << array.getAllArea() << std::endl;

    Figure* figure = array[1];
    std::cout << "Figure at index 1: ";
    figure->print(std::cout);
    std::cout << "Area: " << static_cast<double>(*figure) << std::endl;

    return 0;
}
