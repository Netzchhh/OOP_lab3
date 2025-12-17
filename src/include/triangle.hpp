#pragma once

#include <algorithm>
#include <cmath>

#include "figure.hpp"


class Triangle : public Figure {
   protected:
    double getArea() const override;

   public:
    Triangle();
    Triangle(const Point& point1, const Point& point2, const Point& point3);
    Triangle(const Triangle& other);

    Point getCenter() const override;

    void print(std::ostream& os) const override;
    void read(std::istream& is) override;

    Triangle& operator=(const Triangle& other);
    Triangle& operator=(Triangle&& other) noexcept;

    bool operator==(const Triangle& other) const;
    bool operator==(const Figure& other) const override;

    std::unique_ptr<Figure> clone() const override;
};