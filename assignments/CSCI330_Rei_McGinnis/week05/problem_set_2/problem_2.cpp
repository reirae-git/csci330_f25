#include <cmath>
#include <iostream>

struct Shape {
  virtual ~Shape() = default;
  virtual double area() const = 0;
  virtual double perimeter() const = 0;
  // Add your pure virtual functions here

  // This can be implemented in base class
  virtual void display_info() const {
    std::cout << "Area: " << area() << ", Perimeter: " << perimeter() << "\n";
  }
};

struct Circle : Shape {
  Circle(double r) : radius(r) {}
  // Implement the pure virtual functions here
  double area() const override { return M_PI * radius * radius; }
  double perimeter() const override { return 2 * M_PI * radius; }
  ~Circle() override = default;

 private:
  double radius;
};

struct Rectangle : Shape {
  Rectangle(double w, double h) : width(w), height(h) {}
  // Implement the pure virtual functions here
  double area() const override { return width * height; }
  double perimeter() const override { return 2 * (width + height); }
  ~Rectangle() override = default;

 private:
  double width;
  double height;
};

int main() {
  Shape* shapes[2] = {new Circle(5.0), new Rectangle(4.0, 6.0)};
  for (int i = 0; i < 2; i++) {
    shapes[i]->display_info();
    delete shapes[i];
  }
  return 0;
}