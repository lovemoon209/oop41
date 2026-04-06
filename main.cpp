#include <cmath>
#include <cstdlib>
#include <cxxabi.h>
#include <iostream>
#include <memory>
#include <string>

class Shape {
protected:
  std::string name;

public:
  explicit Shape(std::string shapeName) : name(std::move(shapeName)) {}
  virtual ~Shape() = default;

  virtual double perimeter() const = 0;

  const std::string &getName() const { return name; }
};

class Rectangle : public Shape {
private:
  double width;
  double height;

public:
  Rectangle(double rectangleWidth, double rectangleHeight)
      : Shape("Прямокутник"), width(rectangleWidth), height(rectangleHeight) {}

  double perimeter() const override { return 2.0 * (width + height); }
};

class Circle : public Shape {
private:
  double radius;

public:
  explicit Circle(double circleRadius)
      : Shape("Коло"), radius(circleRadius) {}

  double perimeter() const override {
    return 2.0 * std::acos(-1.0) * radius;
  }
};

class RightTriangle : public Shape {
private:
  double legA;
  double legB;

public:
  RightTriangle(double firstLeg, double secondLeg)
      : Shape("Прямокутний трикутник"), legA(firstLeg), legB(secondLeg) {}

  double perimeter() const override {
    return legA + legB + std::sqrt(legA * legA + legB * legB);
  }
};

class Trapezoid : public Shape {
private:
  double firstBase;
  double secondBase;
  double leftSide;
  double rightSide;

public:
  Trapezoid(double lowerBase, double upperBase, double left, double right)
      : Shape("Трапеція"), firstBase(lowerBase), secondBase(upperBase),
        leftSide(left), rightSide(right) {}

  double perimeter() const override {
    return firstBase + secondBase + leftSide + rightSide;
  }
};

std::string demangleTypeName(const char *mangledName) {
  int status = 0;
  std::unique_ptr<char, decltype(&std::free)> buffer(
      abi::__cxa_demangle(mangledName, nullptr, nullptr, &status), &std::free);

  if (status == 0 && buffer) {
    return buffer.get();
  }

  return mangledName;
}

int main() {
  Rectangle rectangle(5.0, 3.0);
  Circle circle(4.0);
  RightTriangle triangle(3.0, 4.0);
  Trapezoid trapezoid(10.0, 6.0, 4.0, 5.0);

  Shape *shapes[] = {&rectangle, &circle, &triangle, &trapezoid};

  std::cout << "Поліморфний масив вказівників на абстрактний клас Shape:\n\n";

  for (Shape *shape : shapes) {
    std::cout << "Фігура: " << shape->getName() << '\n';
    std::cout << "Справжній тип об'єкта: "
              << demangleTypeName(typeid(*shape).name()) << '\n';
    std::cout << "Периметр = " << shape->perimeter() << "\n\n";
  }

  return 0;
}
