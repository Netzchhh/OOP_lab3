#include "octagon.hpp"

#include <gtest/gtest.h>

TEST(OctagonTest, DefaultConstructor) {
    Octagon octagon;

    EXPECT_EQ(octagon.getSize(), 8);

    const Point* points = octagon.getPoints();
    Point expected{0, 0};

    for (size_t i = 0; i < 8; ++i)
        EXPECT_TRUE(points[i] == expected);
}

TEST(OctagonTest, ParameterizedConstructor) {
    Octagon octagon({1, 0}, {3, 0}, {4, 1}, {4, 3}, {3, 4}, {1, 4}, {0, 3}, {0, 1});

    EXPECT_EQ(octagon.getSize(), 4);

    const Point* points = octagon.getPoints();
    Point point1{1, 0};
    Point point2{3, 0};
    Point point3{4, 1};
    Point point4{4, 3};
    Point point5{3, 4};
    Point point6{1, 4};
    Point point7{0, 3};
    Point point8{0, 1};

    EXPECT_TRUE(points[0] == point1);
    EXPECT_TRUE(points[1] == point2);
    EXPECT_TRUE(points[2] == point3);
    EXPECT_TRUE(points[3] == point4);
    EXPECT_TRUE(points[4] == point5);
    EXPECT_TRUE(points[5] == point6);
    EXPECT_TRUE(points[6] == point7);
    EXPECT_TRUE(points[7] == point8);
}

TEST(OctagonTest, CopyConstructor) {
    Octagon octagon1({1, 0}, {3, 0}, {4, 1}, {4, 3}, {3, 4}, {1, 4}, {0, 3}, {0, 1});
    Octagon octagon2(octagon1);

    EXPECT_TRUE(octagon1 == octagon2);
}

TEST(OctagonTest, MoveAssignment) {
    Octagon octagon1({1, 0}, {3, 0}, {4, 1}, {4, 3}, {3, 4}, {1, 4}, {0, 3}, {0, 1});
    Octagon octagon2;
    octagon2 = std::move(octagon1);

    EXPECT_EQ(octagon2.getSize(), 8);

    const Point* points = octagon2.getPoints();
    Point point1{1, 0};
    Point point2{3, 0};
    Point point3{4, 1};
    Point point4{4, 3};
    Point point5{3, 4};
    Point point6{1, 4};
    Point point7{0, 3};
    Point point8{0, 1};

    EXPECT_TRUE(points[0] == point1);
    EXPECT_TRUE(points[1] == point2);
    EXPECT_TRUE(points[2] == point3);
    EXPECT_TRUE(points[3] == point4);
    EXPECT_TRUE(points[4] == point5);
    EXPECT_TRUE(points[5] == point6);
    EXPECT_TRUE(points[6] == point7);
    EXPECT_TRUE(points[7] == point8);
}

TEST(OctagonTest, AreaCalculation) {
    Octagon octagon({1, 0}, {3, 0}, {4, 1}, {4, 3}, {3, 4}, {1, 4}, {0, 3}, {0, 1});

    EXPECT_DOUBLE_EQ(static_cast<double>(octagon), 14.0);
}

TEST(OctagonTest, CenterCalculation) {
    Octagon octagon({1, 0}, {3, 0}, {4, 1}, {4, 3}, {3, 4}, {1, 4}, {0, 3}, {0, 1});
    Point center = octagon.getCenter();

    EXPECT_DOUBLE_EQ(center.x, 2.0);
    EXPECT_DOUBLE_EQ(center.y, 2.0);
}

TEST(OctagonTest, InputOutput) {
    std::istringstream input("1 0 3 0 4 1 4 3 3 4 1 4 0 3 0 1");
    Octagon octagon;

    octagon.read(input);
    std::ostringstream output;
    octagon.print(output);

    EXPECT_EQ(output.str(), "(1,0) (3,0) (4,1) (4,3) (3,4) (1,4) (0,3) (0,1)");
}

TEST(OctagonTest, EqualityOperator) {
    Octagon octagon1({1, 0}, {3, 0}, {4, 1}, {4, 3}, {3, 4}, {1, 4}, {0, 3}, {0, 1});
    Octagon octagon2({1, 0}, {3, 0}, {4, 1}, {4, 3}, {3, 4}, {1, 4}, {0, 3}, {0, 1});
    Octagon octagon3({1, 0}, {3, 0}, {4, 1}, {4, 3}, {3, 3}, {1, 4}, {0, 3}, {0, 1});

    EXPECT_TRUE(octagon1 == octagon2);
    EXPECT_FALSE(octagon1 == octagon3);
}

TEST(OctagonTest, Clone) {
    Octagon octagon1({1, 0}, {3, 0}, {4, 1}, {4, 3}, {3, 4}, {1, 4}, {0, 3}, {0, 1});
    auto octagon2 = octagon1.clone();

    EXPECT_TRUE(octagon1 == *octagon2);
}