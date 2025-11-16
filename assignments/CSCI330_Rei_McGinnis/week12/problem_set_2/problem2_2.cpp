#include <chrono>
#include <functional>
#include <iostream>
#include <limits>
#include <optional>
#include <sstream>
#include <string>
#include <tuple>

using BenchmarkResult =
    std::tuple<double, double,
               double>;  // min_time, max_time, avg_time (in milliseconds)

class Benchmarker {
 public:
  // Run a function multiple times and return timing statistics
  template <typename Func>
  static BenchmarkResult benchmark(Func function, int iterations = 1000) {
    using namespace std::chrono;
    double min_time = std::numeric_limits<double>::max();
    double max_time = 0.0;
    double total_time = 0.0;

    for (int i = 0; i < iterations; ++i) {
      auto start = high_resolution_clock::now();
      function();
      auto end = high_resolution_clock::now();

      duration<double, std::milli> duration_ms = end - start;
      double duration = duration_ms.count();

      if (duration < min_time) min_time = duration;
      if (duration > max_time) max_time = duration;
      total_time += duration;
    }

    double avg_time = total_time / iterations;
    return std::make_tuple(min_time, max_time, avg_time);
  }

  // Format benchmark results as a string
  static std::string format_results(const BenchmarkResult& results) {
    std::ostringstream oss;
    oss << "Min Time: " << std::get<0>(results) << " ms, "
        << "Max Time: " << std::get<1>(results) << " ms, "
        << "Avg Time: " << std::get<2>(results) << " ms";
    return oss.str();
  }

  // Compare two benchmark results - returns optional<string> with comparison
  static std::optional<std::string> compare_results(
      const BenchmarkResult& result1, const BenchmarkResult& result2,
      const std::string& name1 = "Function 1",
      const std::string& name2 = "Function 2") {
    double avg1 = std::get<2>(result1);
    double avg2 = std::get<2>(result2);
    if (avg1 < avg2) {
      double speedup = avg2 / avg1;
      std::ostringstream oss;
      oss << name1 << " is faster than " << name2 << " by a factor of "
          << speedup;
      return oss.str();
    } else if (avg2 < avg1) {
      double speedup = avg1 / avg2;
      std::ostringstream oss;
      oss << name2 << " is faster than " << name1 << " by a factor of "
          << speedup;
      return oss.str();
    } else {
      return std::nullopt;  // same speed
    }
  }
};

int main() {
  // Test functions
  auto fast_function = []() {
    int sum = 0;
    for (int i = 0; i < 100; ++i) sum += i;
    return sum;
  };

  auto slow_function = []() {
    int sum = 0;
    for (int i = 0; i < 10000; ++i) sum += i;
    return sum;
  };

  auto fast_results = Benchmarker::benchmark(fast_function, 1000);
  auto slow_results = Benchmarker::benchmark(slow_function, 100);

  std::cout << "Fast function: " << Benchmarker::format_results(fast_results)
            << std::endl;
  std::cout << "Slow function: " << Benchmarker::format_results(slow_results)
            << std::endl;

  auto comparison =
      Benchmarker::compare_results(fast_results, slow_results, "Fast", "Slow");
  if (comparison) {
    std::cout << *comparison << std::endl;
  }
}