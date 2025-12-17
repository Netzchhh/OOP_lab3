#include "triangle.hpp"
#include <algorithm>
#include <cmath>
#include <memory>

Triangle::Triangle() {
    size_ = 3;
    points_ = new Point[size_];
}

Triangle::Triangle(const Point& p1, const Point& p2, const Point& p3) {
    size_ = 3;
    points_ = new Point[size_]{p1, p2, p3};
}

Triangle::Triangle(const Triangle& other) {
    size_ = other.size_;
    points_ = new Point[size_];
    for (size_t i = 0; i < size_; ++i)
        points_[i] = other.points_[i];
}

Point Triangle::getCenter() const {
    double cx = 0, cy = 0;
    for (size_t i = 0; i < size_; ++i) {
        cx += points_[i].x;
        cy += points_[i].y;
    }
    return Point{cx / size_, cy / size_};
}

double Triangle::getArea() const {
    // Формула Гаусса (shoelace formula) для треугольника
    double area = 0.0;
    for (size_t i = 0; i < size_; ++i) {
        size_t j = (i + 1) % size_;
        area += points_[i].x * points_[j].y;
        area -= points_[j].x * points_[i].y;
    }
    return std::abs(area) / 2.0;
}

void Triangle::print(std::ostream& os) const {
    for (size_t i = 0; i < size_; ++i)
        os << "(" << points_[i].x << "," << points_[i].y << ") ";
}

void Triangle::read(std::istream& is) {
    if (points_)
        delete[] points_;
    size_ = 3;
    points_ = new Point[size_];
    for (size_t i = 0; i < size_; ++i)
        is >> points_[i].x >> points_[i].y;
}

Triangle& Triangle::operator=(const Triangle& other) {
    if (this == &other)
        return *this;
    Figure::operator=(other);
    return *this;
}

Triangle& Triangle::operator=(Triangle&& other) noexcept {
    if (this == &other)
        return *this;
    Figure::operator=(std::move(other));
    return *this;
}

bool Triangle::operator==(const Triangle& other) const {
    if (size_ != other.size_)
        return false;
    Point sorted1[3];
    Point sorted2[3];
    std::copy(points_, points_ + size_, sorted1);
    std::copy(other.points_, other.points_ + size_, sorted2);
    auto cmp = [](const Point& a, const Point& b) {
        return (a.x < b.x) || (a.x == b.x && a.y < b.y);
    };
    std::sort(sorted1, sorted1 + size_, cmp);
    std::sort(sorted2, sorted2 + size_, cmp);
    for (size_t i = 0; i < size_; ++i)
        if (!(sorted1[i] == sorted2[i]))
            return false;
    return true;
}

bool Triangle::operator==(const Figure& other) const {
    if (const Triangle* triangle = dynamic_cast<const Triangle*>(&other))
        return *this == *triangle;
    return false;
}

std::unique_ptr<Figure> Triangle::clone() const {
    return std::unique_ptr<Figure>(new Triangle(*this));
}