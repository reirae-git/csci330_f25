#include <iostream>

int main() {
  std::cout << "Enter numeric grade (0-100): ";
  int grade;
  std::cin >> grade;
  // didnt use a do while loop so that the error message could be done like this
  while (grade < 0 || grade > 100) {
    std::cout << "Error: Grade must be between 0 and 100\n\n";
    std::cout << "Enter numeric grade (0-100): ";
    std::cin >> grade;
  }
  grade /= 10;
  switch (grade) {
    case 10:
      std::cout << "Grade: A\n";
      break;
    case 9:
      std::cout << "Grade: A\n";
      break;
    case 8:
      std::cout << "Grade: B\n";
      break;
    case 7:
      std::cout << "Grade: C\n";
      break;
    default:
      std::cout << "Grade: F\n";
  }
  // TODO: Validate input
  // TODO: Convert to letter grade using switch
  // TODO: Print result

  return 0;
}