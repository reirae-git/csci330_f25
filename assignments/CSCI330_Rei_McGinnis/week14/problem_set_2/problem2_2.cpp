/*
1. Creates two `std::set<int>` objects with different numbers
2. Implements functions to find:
   - Union of two sets (elements in either set)
   - Intersection (elements in both sets)
   - Difference (elements in first set but not second)
3. Uses `std::set_union`, `std::set_intersection`, and `std::set_difference`
   */

#include <algorithm>
#include <iostream>
#include <iterator>
#include <set>

std::set<int> setUnion(const std::set<int>& set1, const std::set<int>& set2) {
  std::set<int> resultSet;
  std::set_union(set1.begin(), set1.end(), set2.begin(), set2.end(),
                 std::inserter(resultSet, resultSet.begin()));
  return resultSet;
}
std::set<int> setIntersection(const std::set<int>& set1,
                              const std::set<int>& set2) {
  std::set<int> resultSet;
  std::set_intersection(set1.begin(), set1.end(), set2.begin(), set2.end(),
                        std::inserter(resultSet, resultSet.begin()));
  return resultSet;
}
std::set<int> setDifference(const std::set<int>& set1,
                            const std::set<int>& set2) {
  std::set<int> resultSet;
  std::set_difference(set1.begin(), set1.end(), set2.begin(), set2.end(),
                      std::inserter(resultSet, resultSet.begin()));
  return resultSet;
}

int main() {
  std::set<int> setA = {1, 2, 3, 4, 5};
  std::set<int> setB = {4, 5, 6, 7, 8};
  std::set<int> unionSet = setUnion(setA, setB);
  std::set<int> intersectionSet = setIntersection(setA, setB);
  std::set<int> differenceSet = setDifference(setA, setB);
  std::cout << "Union: ";
  for (int num : unionSet) {
    std::cout << num << " ";
  }
  std::cout << "\nIntersection: ";
  for (int num : intersectionSet) {
    std::cout << num << " ";
  }
  std::cout << "\nDifference (A - B): ";
  for (int num : differenceSet) {
    std::cout << num << " ";
  }
  std::cout << std::endl;
  return 0;
}
