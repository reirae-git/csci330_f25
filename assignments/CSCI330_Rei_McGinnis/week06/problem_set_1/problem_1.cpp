#include <iostream>
#include <type_traits>

template <typename T>
T absolute_value(T value) {
  return (value < 0) ? -value : value;
}

// Safe division template
template <typename T1, typename T2>
auto safe_divide(T1 numerator, T2 denominator)
    -> decltype(numerator / denominator) {
  if (denominator == 0) {
    return 0;
  }
  return numerator / denominator;
}

// Swap template
template <typename T>
void swap_values(T& a, T& b) {
  T temp = a;
  a = b;
  b = temp;
}

int main() {
  // Test absolute_value
  std::cout << "=== Absolute Value Tests ===" << std::endl;
  std::cout << "absolute_value(-5) = " << absolute_value(-5) << std::endl;
  std::cout << "absolute_value(-3.14) = " << absolute_value(-3.14) << std::endl;
  std::cout << "absolute_value(42) = " << absolute_value(42) << std::endl;

  // Test safe_divide
  std::cout << "\n=== Safe Division Tests ===" << std::endl;
  std::cout << "10 / 2 = " << safe_divide(10, 2) << std::endl;
  std::cout << "10.5 / 2 = " << safe_divide(10.5, 2) << std::endl;
  std::cout << "10 / 0 = " << safe_divide(10, 0) << " (division by zero)"
            << std::endl;

  // Test swap
  std::cout << "\n=== Swap Tests ===" << std::endl;
  int x = 10, y = 20;
  std::cout << "Before swap: x=" << x << ", y=" << y << std::endl;
  swap_values(x, y);
  std::cout << "After swap: x=" << x << ", y=" << y << std::endl;

  return 0;
}