#include <cstdio>
#include <iostream>
#include <limits>

// TODO: Implement these functions
double add(double a, double b) { return (a + b); }

double subtract(double a, double b) { return (a - b); }

double multiply(double a, double b) { return (a * b); }

double divide(double a, double b) {
  if (b == 0) {
    throw std::runtime_error("Division by zero is not allowed.");
  }
  return (a / b);
}

int main() {
  // TODO: Create array of function pointers
  double (*operations[])(double, double) = {add, subtract, multiply, divide};
  const char* op_names[] = {"Add", "Subtract", "Multiply", "Divide"};

  double a, b;
  int choice;
  double ans;
  while (true) {
    std::cout << "Enter two numbers: ";
    if (!(std::cin >> a >> b)) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(),
                      '\n');  // Skip bad input
      std::cout << "Invalid input. Please enter a number.\n";
      continue;
    }

    std::cout << "\nSelect operation:\n";
    for (int i = 0; i < 4; i++) {
      std::cout << i + 1 << ". " << op_names[i] << "\n";
    }
    std::cout << "Choice: ";
    if (!(std::cin >> choice)) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(),
                      '\n');  // Skip bad input
      std::cout << "Invalid input. Please enter a number.\n";
      continue;
    }
    if (choice > 4 || choice < 1) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(),
                      '\n');  // Skip bad input
      std::cout << "Invalid input. Please enter a number between 1 and 4.\n";
      continue;
    }
    try {
      ans = operations[choice - 1](a, b);
      std::cout << a;
      switch (choice) {
        case 1:
          std::cout << " + ";
          break;
        case 2:
          std::cout << " - ";
          break;
        case 3:
          std::cout << " * ";
          break;
        case 4:
          std::cout << " / ";
          break;
      }
      std::cout << b << " = " << std::to_string(ans) << std::endl;
    } catch (const std::exception& e) {
      std::cout << "Error: " << e.what() << std::endl;
    }
    break;
  }
  // TODO: Validate choice and call appropriate function
  // TODO: Display result
  // question took an hour because input validation is difficult and i couldnt
  // figure out shortening the ans
  return 0;
}