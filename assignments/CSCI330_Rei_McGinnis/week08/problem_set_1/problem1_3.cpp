#include <iostream>
#include <vector>

int main() {
  std::vector<double> temperatures = {68.5, 72.1, 69.8, 74.2, 71.5, 73.0, 70.2};
  std::cout << "{";
  for (auto i = 0; i < temperatures.size(); i++) {
    if (!i == 0) {  // doing this method so i can print it like this
      std::cout << ", ";
    }
    std::cout << (temperatures.at(i));
  }
  std::cout << "}\n";
  double average = 0;
  for (auto temperature : temperatures) {
    average += temperature;
  }
  average /= temperatures.size();
  std::cout << "The average temperature was: " << average << "\n";
  for (auto& temperature : temperatures) {
    temperature += 2.0;
  }
  std::cout << "{";
  for (auto i = 0; i < temperatures.size(); i++) {
    if (!i == 0) {
      std::cout << ", ";
    }
    std::cout << (temperatures.at(i));
  }
  std::cout << "}\n";
  // TODO: Display all temperatures
  // TODO: Calculate average
  // TODO: Count above average
  // TODO: Add 2.0 to all temperatures
  // TODO: Display modified temperatures

  return 0;
}