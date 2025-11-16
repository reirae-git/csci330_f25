#include <algorithm>
#include <cassert>
#include <chrono>
#include <iostream>
#include <limits>
#include <optional>
#include <sstream>
#include <string>
#include <tuple>
#include <type_traits>
#include <variant>
#include <vector>

using DataPoint = std::variant<int, double, std::string>;
using ProcessingResult =
    std::tuple<size_t, size_t,
               double>;  // processed_count, error_count, processing_time_ms
using DataSummary = std::tuple<std::optional<double>, std::optional<double>,
                               size_t>;  // min, max, count

class DataAnalyzer {
 private:
  std::vector<DataPoint> data;

 public:
  // Load data from different sources
  void add_data_point(const DataPoint& point) { data.push_back(point); }
  void load_from_strings(const std::vector<std::string>& raw_data) {
    for (const auto& str : raw_data) {
      try {
        size_t idx;
        int int_value = std::stoi(str, &idx);
        if (idx == str.size()) {
          data.push_back(int_value);
          continue;
        }
      } catch (...) {
      }

      try {
        size_t idx;
        double double_value = std::stod(str, &idx);
        if (idx == str.size()) {
          data.push_back(double_value);
          continue;
        }
      } catch (...) {
      }

      data.push_back(str);
    }
  }

  // Process data with error handling and timing
  ProcessingResult process_data() {
    using namespace std::chrono;
    size_t processed_count = 0;
    size_t error_count = 0;

    auto start_time = steady_clock::now();

    for (const auto& point : data) {
      try {
        std::visit(
            [&](const auto& value) {
              using T = std::decay_t<decltype(value)>;
              if constexpr (std::is_same_v<T, int>) {
                // Simulate processing an integer
                volatile int temp = value * 2;
              } else if constexpr (std::is_same_v<T, double>) {
                // Simulate processing a double
                volatile double temp = value / 2.0;
              } else if constexpr (std::is_same_v<T, std::string>) {
                // Simulate processing a string
                volatile size_t len = value.size();
              }
            },
            point);
        processed_count++;
      } catch (...) {
        error_count++;
      }
    }

    auto end_time = steady_clock::now();
    duration<double, std::milli> processing_duration = end_time - start_time;

    return std::make_tuple(processed_count, error_count,
                           processing_duration.count());
  }

  // Calculate statistics for numeric data only
  DataSummary calculate_numeric_summary() {
    std::vector<double> numeric_values;
    for (const auto& point : data) {
      std::visit(
          [&](const auto& value) {
            using T = std::decay_t<decltype(value)>;
            if constexpr (std::is_same_v<T, int>) {
              numeric_values.push_back(static_cast<double>(value));
            } else if constexpr (std::is_same_v<T, double>) {
              numeric_values.push_back(value);
            }
          },
          point);
    }

    if (numeric_values.empty()) {
      return std::make_tuple(std::nullopt, std::nullopt, 0);
    }

    double min_val =
        *std::min_element(numeric_values.begin(), numeric_values.end());
    double max_val =
        *std::max_element(numeric_values.begin(), numeric_values.end());
    size_t count = numeric_values.size();

    return std::make_tuple(min_val, max_val, count);
  }

  // Get data points of a specific type
  template <typename T>
  std::vector<T> get_data_of_type() {
    std::vector<T> filtered_data;
    for (const auto& point : data) {
      if (auto val = std::get_if<T>(&point)) {
        filtered_data.push_back(*val);
      }
    }
    return filtered_data;
  }

  // Export results with timing information
  std::optional<std::string> export_summary() {
    std::ostringstream oss;
    auto [min_val, max_val, count] = calculate_numeric_summary();
    oss << "Numeric Data Summary:\n";
    if (min_val.has_value()) {
      oss << "Min: " << *min_val << "\n";
    } else {
      oss << "Min: N/A\n";
    }
    if (max_val.has_value()) {
      oss << "Max: " << *max_val << "\n";
    } else {
      oss << "Max: N/A\n";
    }
    oss << "Count: " << count << "\n";
    return oss.str();
  }
};

// Helper class for timing operations
class TimedOperation {
 private:
  std::chrono::steady_clock::time_point start_time;
  std::string operation_name;

 public:
  TimedOperation(const std::string& name) {
    operation_name = name;
    start_time = std::chrono::steady_clock::now();
  }
  ~TimedOperation() {
    auto end_time = std::chrono::steady_clock::now();
    std::chrono::duration<double, std::milli> elapsed = end_time - start_time;
    std::cout << "Operation \"" << operation_name << "\" took "
              << elapsed.count() << " ms." << std::endl;
  }  // Print timing on destruction

  double elapsed_ms() const {
    auto current_time = std::chrono::steady_clock::now();
    std::chrono::duration<double, std::milli> elapsed =
        current_time - start_time;
    return elapsed.count();
  }
};

int main() {
  DataAnalyzer analyzer;
  std::vector<std::string> raw_data = {
      "42",           // int
      "3.14159",      // double
      "hello",        // string
      "99",           // int
      "2.71828",      // double
      "invalid_num",  // string (not convertible to number)
      "world"         // string
  };

  analyzer.load_from_strings(raw_data);

  // Process and analyze
  auto [processed, errors, time_ms] = analyzer.process_data();
  auto [min_val, max_val, numeric_count] = analyzer.calculate_numeric_summary();

  // Verify results
  assert(processed == 7);  // All items processed
  assert(errors ==
         0);  // No processing errors (conversion errors handled gracefully)
  assert(time_ms > 0);  // Some time elapsed

  assert(min_val.has_value() && *min_val == 2.71828);  // Min of numeric values
  assert(max_val.has_value() && *max_val == 99);       // Max of numeric values
  assert(numeric_count == 4);  // 42, 3.14159, 99, 2.71828

  // Test type filtering
  auto strings = analyzer.get_data_of_type<std::string>();
  assert(strings.size() == 3);  // "hello", "invalid_num", "world"

  // Export summary
  auto summary = analyzer.export_summary();
  assert(summary.has_value());
}