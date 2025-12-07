/*
1. Generates 100,000 random integers
2. Inserts them into both `std::map<int, int>` and `std::unordered_map<int,
int>`
3. Measures insertion time for both
4. Measures lookup time for 10,000 random searches in both
5. Reports performance differences */

#include <chrono>
#include <iostream>
#include <map>
#include <random>
#include <unordered_map>

int main() {
  const int numElements = 100000;
  const int numLookups = 10000;
  std::vector<int> randomNumbers(numElements);
  std::vector<int> lookupNumbers(numLookups);
  std::mt19937 rng(std::random_device{}());
  std::uniform_int_distribution<int> dist(1, 1000000);

  for (int& num : randomNumbers) {
    num = dist(rng);
  }
  for (int& num : lookupNumbers) {
    num = dist(rng);
  }

  std::map<int, int> orderedMap;
  auto start = std::chrono::high_resolution_clock::now();
  for (const int& num : randomNumbers) {
    orderedMap[num] = num;
  }
  auto end = std::chrono::high_resolution_clock::now();
  auto orderedInsertDuration =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start);
  std::cout << "Ordered map insertion time: " << orderedInsertDuration.count()
            << " microseconds" << std::endl;

  std::unordered_map<int, int> unorderedMap;
  start = std::chrono::high_resolution_clock::now();
  for (const int& num : randomNumbers) {
    unorderedMap[num] = num;
  }
  end = std::chrono::high_resolution_clock::now();
  auto unorderedInsertDuration =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start);
  std::cout << "Unordered map insertion time: "
            << unorderedInsertDuration.count() << " microseconds" << std::endl;

  start = std::chrono::high_resolution_clock::now();
  for (const int& num : lookupNumbers) {
    volatile auto val = orderedMap.find(num);
  }
  end = std::chrono::high_resolution_clock::now();
  auto orderedLookupDuration =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start);
  std::cout << "Ordered map lookup time: " << orderedLookupDuration.count()
            << " microseconds" << std::endl;

  start = std::chrono::high_resolution_clock::now();
  for (const int& num : lookupNumbers) {
    volatile auto val = unorderedMap.find(num);
  }
  end = std::chrono::high_resolution_clock::now();
  auto unorderedLookupDuration =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start);
  std::cout << "Unordered map lookup time: " << unorderedLookupDuration.count()
            << " microseconds" << std::endl;
  return 0;
}