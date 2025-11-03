#include <functional>
#include <iostream>
#include <string>
#include <vector>

class DataProcessor {
 private:
  std::string processor_name;
  int processing_count;
  std::vector<int> results;

 public:
  DataProcessor(const std::string& name)
      : processor_name(name), processing_count(0) {}

  // TODO: Create a lambda that captures member variables appropriately
  auto create_filter(int threshold) {
    // Return lambda that filters values above threshold
    // Should increment processing_count for each item processed
    // Should capture processor_name by value and processing_count by reference
    return [this, threshold](int value) {
      processing_count++;
      return value > threshold;
    };
  }

  // TODO: Create a lambda factory for transformations
  auto create_transformer(int multiplier, int offset) {
    // Return lambda that applies: value * multiplier + offset
    // Use init captures to store multiplier and offset
    return [m = multiplier, o = offset](int value) { return value * m + o; };
  }

  // TODO: Create a stateful lambda for accumulation
  auto create_accumulator() {
    // Return lambda that keeps running sum
    // Should store sum in capture and return current total each time
    return [sum = 0](int value) mutable {
      sum += value;
      return sum;
    };
  }

  void process_data(const std::vector<int>& input_data) {
    std::cout << "Processing with " << processor_name << ":\n";

    // TODO: Use the lambdas created above to:
    // 1. Filter data (threshold = 10)
    // 2. Transform filtered data (multiply by 2, add 5)
    // 3. Accumulate results
    auto filter = create_filter(10);
    auto transform = create_transformer(2, 5);
    auto accumulate = create_accumulator();
    for (int value : input_data) {
      if (filter(value)) {
        int transformed = transform(value);
        int total = accumulate(transformed);
        std::cout << value << " -> " << transformed << " (total: " << total
                  << ")" << std::endl;
      }
    }
    std::cout << "Items processed: " << processing_count << "\n";
  }

  // TODO: Create a lambda that demonstrates capture lifetime issues
  auto create_problematic_lambda() {
    int local_var = 42;
    // Return lambda that captures local_var by reference
    // This will demonstrate dangling reference problem
    return [&local_var]() { return local_var; };
  }

  // TODO: Fixed version of the above
  auto create_safe_lambda() {
    int local_var = 42;
    // Return lambda that captures local_var safely
    return [local_var]() { return local_var; };
  }
};

int main() {
  DataProcessor processor("NumberCruncher");
  std::vector<int> test_data = {5, 15, 8, 22, 3, 18, 12, 7};

  processor.process_data(test_data);

  // TODO: Demonstrate the problematic vs safe lambda
  std::cout << "\nTesting lambda lifetime:\n";
  auto problematic = processor.create_problematic_lambda();
  auto safe = processor.create_safe_lambda();

  std::cout << "Problematic: " << problematic() << " (undefined behavior!)\n";
  std::cout << "Safe: " << safe() << "\n";
  return 0;
}