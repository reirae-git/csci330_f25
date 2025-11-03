#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
  // TODO: Create a generic lambda for printing with custom format
  auto printer = [](const auto& item, const std::string& prefix = "") {
    std::cout << prefix << item;
  };

  // TODO: Create a generic lambda for comparison
  auto less_than = [](const auto& a, const auto& b) { return a < b; };

  // TODO: Create a generic lambda for transformation
  auto doubler = [](auto item) { return item + item; };

  // Test with integers
  std::vector<int> numbers = {1, 2, 3, 4, 5};
  std::cout << "Original numbers: ";
  std::for_each(numbers.begin(), numbers.end(),
                [&printer](const auto& n) { printer(n, " "); });
  std::cout << "\n";

  // TODO: Use doubler with transform on numbers
  std::transform(numbers.begin(), numbers.end(), numbers.begin(), doubler);
  std::cout << "Doubled numbers: ";
  std::for_each(numbers.begin(), numbers.end(),
                [&printer](const auto& n) { printer(n, " "); });
  std::cout << "\n";

  // Test with strings
  std::vector<std::string> words = {"hello", "world", "cpp", "lambda"};
  std::cout << "Original words: ";
  // TODO: Print words using generic printer
  std::for_each(words.begin(), words.end(),
                [&printer](const auto& w) { printer(w, " "); });
  std::cout << "\n";
  // TODO: Use doubler with transform on strings (should concatenate with
  // itself)
  std::transform(words.begin(), words.end(), words.begin(), doubler);
  std::cout << "Doubled words: ";
  std::for_each(words.begin(), words.end(),
                [&printer](const auto& w) { printer(w, " "); });
  std::cout << "\n";

  // Test comparison with different types
  std::cout << "5 < 10: " << less_than(5, 10) << "\n";
  std::cout << "hello < world: "
            << less_than(std::string("hello"), std::string("world")) << "\n";

  // TODO: Use generic comparison with std::sort
  std::sort(numbers.begin(), numbers.end(), less_than);
  std::cout << "Sorted numbers: ";
  std::for_each(numbers.begin(), numbers.end(),
                [&printer](const auto& n) { printer(n, " "); });
  std::cout << "\n";
  return 0;
}