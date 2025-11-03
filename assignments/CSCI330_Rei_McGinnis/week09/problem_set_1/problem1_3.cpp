#include <iostream>
#include <vector>

// Comparison function type - returns true if first should come before second
typedef bool (*Comparator)(int a, int b);

// TODO: Implement comparison functions
bool ascending(int a, int b) { return (a < b); }

bool descending(int a, int b) { return (a > b); }

// TODO: Implement simple bubble sort with custom comparator
void sort_with_comparator(std::vector<int>& data, Comparator comp) {
  // Your implementation here - use bubble sort for simplicity
  int a, b;
  for (int i = 0; i < data.size() - 1; i++) {
    for (int j = 0; j < data.size() - 1; j++) {
      if (!comp(data.at(j), data.at(j + 1))) {
        std::swap(data[j], data[j + 1]);
      }
    }
  }
}

void print_vector(const std::vector<int>& data) {
  for (int n : data) {
    std::cout << n << " ";
  }
  std::cout << "\n";
}

int main() {
  std::vector<int> numbers = {64, 34, 25, 12, 22, 11, 90};

  std::cout << "Original: ";
  print_vector(numbers);
  std::cout << "Ascending: ";
  sort_with_comparator(numbers, ascending);
  print_vector(numbers);
  std::cout << "Descending: ";
  sort_with_comparator(numbers, descending);
  print_vector(numbers);
  // TODO: Sort ascending
  // TODO: Sort descending
  // TODO: Show results

  return 0;
}