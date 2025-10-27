#include <iostream>

int main() {
  int size;
  char mode;

  std::cout << "Enter pattern size (1-10): ";
  std::cin >> size;
  while (size < 0 || size > 10) {
    std::cout << "Please input a size within the range (1-10)\n\n";
    std::cout << "Enter pattern size (1-10): ";
    std::cin >> size;
  }

  std::cout << "Show all rows (a) or odd rows only (o)? ";
  std::cin >> mode;
  while (mode != 'a' && mode != 'o') {
    std::cout << "Please input a valid mode (a) or (o)\n\n";
    std::cout << "Show all rows (a) or odd rows only (o)? ";
    std::cin >> mode;
  }

  for (int i = 1; i < size + 1; i++) {
    if ((mode == 'o') && (i % 2 == 0)) {
      continue;
    }
    for (int j = 1; j < i + 1; j++) {
      std::cout << (j);
    }
    std::cout << "\n";
  }

  // TODO: Validate inputs
  // TODO: Generate pattern with nested loops
  // TODO: Use continue for odd-only mode

  return 0;
}