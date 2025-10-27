#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

double safe_divide(double numerator, double denominator) {
  if (denominator == 0) {
    throw std::runtime_error("Division by 0!");
  }
  return (numerator / denominator);
}

int main() {
  double a, b;
  char operation;

  while (true) {
    std::cout << "Enter calculation (a op b) or 'q' to quit: ";

    if (!(std::cin >> a >> operation >> b)) {
      if (std::cin.eof()) break;
      std::cin.clear();
      std::string input;
      std::cin >> input;
      if ((input == "q") || (input == "Q")) {
        break;
      }

      std::cout << "Please input a valid calculation (valid operations are: "
                   "(* / + -))\n\n";
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      continue;
    }

    try {
      double product;
      switch (operation) {
        case '*':
          product = a * b;
          break;
        case '/':
          product = safe_divide(a, b);
          break;
        case '+':
          product = a + b;
          break;
        case '-':
          product = a - b;
          break;
        default:
          throw std::runtime_error(
              "Improper operation! (valid operations are: (* / + -))");
      }
      std::cout << a << " " << operation << " " << b << " = " << product
                << "\n";
    } catch (const std::runtime_error& e) {
      std::cout << "Error: " << e.what() << "\n";
    }
  }

  return 0;
}