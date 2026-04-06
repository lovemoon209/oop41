// shapes.h
#ifndef SHAPES_H
#define SHAPES_H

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
  double width, height;

public:
  Rectangle(double w, double h) : Shape("Прямокутник"), width(w), height(h) {}
  double perimeter() const override { return 2.0 * (width + height); }
};

class Circle : public Shape {
  double radius;

public:
  explicit Circle(double r) : Shape("Коло"), radius(r) {}
  double perimeter() const override { return 2.0 * std::acos(-1.0) * radius; }
};

class RightTriangle : public Shape {
  double legA, legB;

public:
  RightTriangle(double a, double b)
      : Shape("Прямокутний трикутник"), legA(a), legB(b) {}
  double perimeter() const override {
    return legA + legB + std::sqrt(legA * legA + legB * legB);
  }
};

class Trapezoid : public Shape {
  double b1, b2, s1, s2;

public:
  Trapezoid(double base1, double base2, double side1, double side2)
      : Shape("Трапеція"), b1(base1), b2(base2), s1(side1), s2(side2) {}
  double perimeter() const override { return b1 + b2 + s1 + s2; }
};

inline std::string demangleTypeName(const char *mangledName) {
  int status = 0;
  std::unique_ptr<char, decltype(&std::free)> buffer(
      abi::__cxa_demangle(mangledName, nullptr, nullptr, &status), &std::free);
  return (status == 0 && buffer) ? buffer.get() : mangledName;
}

#endif