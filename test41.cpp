#include "shapes.h"
#include <gtest/gtest.h>

TEST(ShapeTest, RectanglePerimeter) {
  Rectangle rect(5.0, 3.0);
  EXPECT_DOUBLE_EQ(rect.perimeter(), 16.0);
}

TEST(ShapeTest, CirclePerimeter) {
  Circle circ(4.0);
  double expected = 2.0 * std::acos(-1.0) * 4.0;
  EXPECT_NEAR(circ.perimeter(), expected, 1e-9);
}

TEST(ShapeTest, RightTrianglePerimeter) {
  RightTriangle tri(3.0, 4.0);
  EXPECT_DOUBLE_EQ(tri.perimeter(), 12.0);
}

TEST(ShapeTest, TrapezoidPerimeter) {
  Trapezoid trap(10.0, 6.0, 4.0, 5.0);
  EXPECT_DOUBLE_EQ(trap.perimeter(), 25.0);
}

TEST(PolymorphismTest, RealTypeCheck) {
  Circle circle(1.0);
  Shape *shapePtr = &circle;
  std::string realType = demangleTypeName(typeid(*shapePtr).name());
  EXPECT_EQ(realType, "Circle");
}