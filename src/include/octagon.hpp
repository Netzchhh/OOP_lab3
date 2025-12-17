#pragma once

#include <algorithm>
#include <cmath>

#include "figure.hpp"


class Octagon : public Figure {
   protected:
    double getArea() const override;

   public:
    Octagon();
    Octagon(const Point& point1, const Point& point2, const Point& point3, const Point& point4, 
        const Point& point5, const Point& point6, const Point& point7, const Point& point8);
    Octagon(const Octagon& other);

    Point getCenter() const override;

    void print(std::ostream& os) const override;
    void read(std::istream& is) override;

    Octagon& operator=(const Octagon& other);
    Octagon& operator=(Octagon&& other) noexcept;

    bool operator==(const Octagon& other) const;
    bool operator==(const Figure& other) const override;

    std::unique_ptr<Figure> clone() const override;
};