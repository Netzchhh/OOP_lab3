#include "triangle.hpp"

#include <gtest/gtest.h>

TEST(TriangleTest, DefaultConstructor) {
    Triangle triangle;

    EXPECT_EQ(triangle.getSize(), 3);

    const Point* points = triangle.getPoints();
    Point expected{0, 0};

    for (size_t i = 0; i < 3; ++i)
        EXPECT_TRUE(points[i] == expected);
}

TEST(TriangleTest, ParameterizedConstructor) {
    Triangle triangle({0, 0}, {3, 0}, {1.5, 2});

    EXPECT_EQ(triangle.getSize(), 3);

    const Point* points = triangle.getPoints();
    Point point1{0, 0};
    Point point2{3, 0};
    Point point3{1.5, 2};

    EXPECT_TRUE(points[0] == point1);
    EXPECT_TRUE(points[1] == point2);
    EXPECT_TRUE(points[2] == point3);
}

TEST(TriangleTest, CopyConstructor) {
    Triangle triangle1({0, 0}, {3, 0}, {1.5, 2});
    Triangle triangle2(triangle1);

    EXPECT_TRUE(triangle1 == triangle2);
}

TEST(TriangleTest, MoveAssignment) {
    Triangle triangle1({0, 0}, {3, 0}, {1.5, 2});
    Triangle triangle2;
    triangle2 = std::move(triangle1);

    EXPECT_EQ(triangle2.getSize(), 3);

    const Point* points = triangle2.getPoints();
    Point point1{0, 0};
    Point point2{3, 0};
    Point point3{1.5, 2};

    EXPECT_TRUE(points[0] == point1);
    EXPECT_TRUE(points[1] == point2);
    EXPECT_TRUE(points[2] == point3);
}

TEST(TriangleTest, AreaCalculation) {
    Triangle triangle({0, 0}, {3, 0}, {1.5, 2});

    EXPECT_DOUBLE_EQ(static_cast<double>(triangle), 3.0);
}

TEST(TriangleTest, CenterCalculation) {
    Triangle triangle({0, 0}, {3, 0}, {1.5, 2});
    Point center = triangle.getCenter();

    EXPECT_DOUBLE_EQ(center.x, 1.5);
    EXPECT_DOUBLE_EQ(center.y, 2.0 / 3.0);
}

TEST(TriangleTest, InputOutput) {
    std::istringstream input("0 0 3 0 1.5 2");
    Triangle triangle;

    triangle.read(input);
    std::ostringstream output;
    triangle.print(output);

    EXPECT_EQ(output.str(), "(0,0) (3,0) (1.5,2) ");
}

TEST(TriangleTest, EqualityOperator) {
    Triangle triangle1({0, 0}, {3, 0}, {1.5, 2});
    Triangle triangle2({0, 0}, {3, 0}, {1.5, 2});
    Triangle triangle3({0, 0}, {4, 0}, {2, 2});

    EXPECT_TRUE(triangle1 == triangle2);
    EXPECT_FALSE(triangle1 == triangle3);
}

TEST(TriangleTest, Clone) {
    Triangle triangle1({0, 0}, {3, 0}, {1.5, 2});
    auto triangle2 = triangle1.clone();

    EXPECT_TRUE(triangle1 == *triangle2);
}