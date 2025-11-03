#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <vector>

// TODO: Implement a statistics accumulator function object
class StatisticsAccumulator {
 private:
  // TODO: Add member variables for count, sum, sum_squares, min, max
  int count;
  double sum;
  double sum_squares;
  double min;
  double max;

 public:
  StatisticsAccumulator() {
    // TODO: Initialize state
    count = 0;
    sum = 0.0;
    sum_squares = 0.0;
    min = std::numeric_limits<double>::max();
    max = std::numeric_limits<double>::lowest();
  }

  // TODO: Implement function call operator
  void operator()(double value) {
    // TODO: Update statistics with new value
    count++;
    sum += value;
    sum_squares += value * value;
    if (value < min) min = value;
    if (value > max) max = value;
  }

  // TODO: Implement getter methods
  double get_mean() const {
    // TODO: Calculate and return mean
    return sum / count;
  }

  double get_variance() const {
    // TODO: Calculate and return variance
    double mean = get_mean();
    return (sum_squares / count) - (mean * mean);
  }

  double get_std_dev() const {
    // TODO: Calculate and return standard deviation
    return std::sqrt(get_variance());
  }

  double get_min() const { return min; }
  double get_max() const { return max; }
  int get_count() const { return count; }

  void reset() {
    count = 0;
    sum = 0.0;
    sum_squares = 0.0;
    min = std::numeric_limits<double>::max();
    max = std::numeric_limits<double>::lowest();
  }
};

// TODO: Implement a histogram function object
class HistogramBuilder {
 private:
  // TODO: Add data structure to store bins and counts
  double min_val;
  double max_val;
  int num_bins;
  double bin_width;
  std::vector<int> bins;

 public:
  HistogramBuilder(double min_val, double max_val, int num_bins) {
    // TODO: Initialize histogram bins
    this->min_val = min_val;
    this->max_val = max_val;
    this->num_bins = num_bins;
    this->bin_width = (max_val - min_val) / num_bins;
    bins.resize(num_bins, 0);
  }

  void operator()(double value) {
    if (value < min_val || value >= max_val) {
      return;  // Ignore out-of-range values
    }
    int bin_index = static_cast<int>((value - min_val) / bin_width);
    bins[bin_index]++;
  }

  void print_histogram() const {
    // TODO: Print histogram bars
    int max_count = *std::max_element(bins.begin(), bins.end());
    const int bar_width = 50;  // Maximum bar width in characters

    for (int i = 0; i < num_bins; i++) {
      double range_start = min_val + i * bin_width;
      double range_end = range_start + bin_width;

      std::cout << std::fixed << std::setprecision(1);
      std::cout << "[" << std::setw(6) << range_start << " - " << std::setw(6)
                << range_end << "): ";

      // Calculate bar length proportional to count
      int bar_length = max_count > 0 ? (bins[i] * bar_width) / max_count : 0;

      // Print bar
      for (int j = 0; j < bar_length; j++) {
        std::cout << "█";
      }

      std::cout << " " << bins[i] << "\n";
    }
  }
};

int main() {
  std::vector<double> data = {23.5, 45.2, 12.8, 67.1, 34.6, 89.3, 56.7, 78.9,
                              43.2, 29.1, 65.4, 87.6, 54.3, 32.8, 76.5};

  std::cout << "Processing " << data.size() << " data points:\n";

  // TODO: Use StatisticsAccumulator with std::for_each
  StatisticsAccumulator stats =
      std::for_each(data.begin(), data.end(), StatisticsAccumulator());
  ;

  // TODO: Print statistics
  std::cout << "Count: " << stats.get_count() << "\n";
  std::cout << "Mean: " << stats.get_mean() << "\n";
  std::cout << "Variance: " << stats.get_variance() << "\n";
  std::cout << "Standard Deviation: " << stats.get_std_dev() << "\
n";
  std::cout << "Min: " << stats.get_min() << "\n";
  std::cout << "Max: " << stats.get_max() << "\n";

  // TODO: Use HistogramBuilder
  HistogramBuilder histogram(0, 100, 10);
  histogram = std::for_each(data.begin(), data.end(), histogram);
  ;
  std::cout << "\nHistogram:\n";
  std::cout << "Range          | Count\n";
  std::cout << "-------------------------\n";
  histogram.print_histogram();
  // TODO: Print histogram

  return 0;
}