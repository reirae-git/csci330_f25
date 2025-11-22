#include <algorithm>
#include <iostream>
#include <iterator>
#include <set>

std::set<int> setUnion(const std::set<int>& set1, const std::set<int>& set2) {
  std::set<int> result;
  std::set_union(set1.begin(), set1.end(), set2.begin(), set2.end(),
                 std::inserter(result, result.begin()));
  return result;
}
std::set<int> setIntersection(const std::set<int>& set1,
                              const std::set<int>& set2) {
  std::set<int> result;
  std::set_intersection(set1.begin(), set1.end(), set2.begin(), set2.end(),
                        std::inserter(result, result.begin()));
  return result;
}
std::set<int> setDifference(const std::set<int>& set1,
                            const std::set<int>& set2) {
  std::set<int> result;
  std::set_difference(set1.begin(), set1.end(), set2.begin(), set2.end(),
                      std::inserter(result, result.begin()));
  return result;
}

int main() {
  std::set<int> set1 = {2, 4, 6, 8, 10};
  std::set<int> set2 = {1, 2, 3, 4, 5};
  std::set<int> add = setUnion(set1, set2);
  std::set<int> intersect = setIntersection(set1, set2);
  std::set<int> subtract = setDifference(set1, set2);

  std::cout << "Union: ";
  for (int x : add) std::cout << x << " ";
  std::cout << "\n";

  std::cout << "Intersection: ";
  for (int x : intersect) std::cout << x << " ";
  std::cout << "\n";

  std::cout << "Difference: ";
  for (int x : subtract) std::cout << x << " ";
  std::cout << "\n";
  return 0;
}