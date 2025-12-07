#include <iostream>
#include <vector>

int main() {
  std::vector<int> numbers{10, 20, 30, 40, 50};

  // TODO: Use iterators to complete these tasks:
  // 1. Print the first element using an iterator
  // 2. Print the last element using an iterator
  // 3. Print all elements using a traditional iterator loop
  std::cout << "First element: " << *numbers.begin() << std::endl;
  std::cout << "Last element: " << *(numbers.end() - 1) << std::endl;
  for (auto it = numbers.begin(); it != numbers.end(); ++it) {
    std::cout << *it << " ";
  }

  return 0;
}