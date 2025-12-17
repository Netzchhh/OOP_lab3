#include "octagon.hpp"
#include <algorithm>
#include <cmath>
#include <memory>

Octagon::Octagon() {
    size_ = 8;
    points_ = new Point[size_];
}

Octagon::Octagon(const Point& p1, const Point& p2, const Point& p3, const Point& p4,
                 const Point& p5, const Point& p6, const Point& p7, const Point& p8) {
    size_ = 8;
    points_ = new Point[size_]{p1, p2, p3, p4, p5, p6, p7, p8};
}

Octagon::Octagon(const Octagon& other) {
    size_ = other.size_;
    points_ = new Point[size_];
    for (size_t i = 0; i < size_; ++i)
        points_[i] = other.points_[i];
}

Point Octagon::getCenter() const {
    double cx = 0, cy = 0;
    for (size_t i = 0; i < size_; ++i) {
        cx += points_[i].x;
        cy += points_[i].y;
    }
    return Point{cx / size_, cy / size_};
}

double Octagon::getArea() const {
    double area = 0.0;
    for (size_t i = 0; i < size_; ++i) {
        size_t j = (i + 1) % size_;
        area += points_[i].x * points_[j].y;
        area -= points_[j].x * points_[i].y;
    }
    return std::abs(area) / 2.0;
}

void Octagon::print(std::ostream& os) const {
    for (size_t i = 0; i < size_; ++i)
        os << "(" << points_[i].x << "," << points_[i].y << ") ";
}

void Octagon::read(std::istream& is) {
    if (points_)
        delete[] points_;
    size_ = 8;
    points_ = new Point[size_];
    for (size_t i = 0; i < size_; ++i)
        is >> points_[i].x >> points_[i].y;
}

Octagon& Octagon::operator=(const Octagon& other) {
    if (this == &other)
        return *this;
    Figure::operator=(other);
    return *this;
}

Octagon& Octagon::operator=(Octagon&& other) noexcept {
    if (this == &other)
        return *this;
    Figure::operator=(std::move(other));
    return *this;
}

bool Octagon::operator==(const Octagon& other) const {
    if (size_ != other.size_)
        return false;
    Point sorted1[8];
    Point sorted2[8];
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

bool Octagon::operator==(const Figure& other) const {
    if (const Octagon* oct = dynamic_cast<const Octagon*>(&other))
        return *this == *oct;
    return false;
}

std::unique_ptr<Figure> Octagon::clone() const {
    return std::unique_ptr<Figure>(new Octagon(*this));
}