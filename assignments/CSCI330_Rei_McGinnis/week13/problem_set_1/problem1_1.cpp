#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
  std::vector<double> grades;
  grades.push_back(74.9);
  grades.push_back(93.8);
  grades.push_back(67.4);
  grades.push_back(87.6);
  grades.push_back(82.1);
  double average =
      std::accumulate(grades.begin(), grades.end(), 0.0) / grades.size();
  double max = *std::max_element(grades.begin(), grades.end());
}