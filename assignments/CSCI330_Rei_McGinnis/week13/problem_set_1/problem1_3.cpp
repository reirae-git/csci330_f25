#include <chrono>
#include <iostream>
#include <list>
#include <string>
#include <vector>

class listClass {
 private:
  std::list<int> list;

 public:
  listClass() : list(10000) {}

  void toFront(int x) {
    auto start = std::chrono::high_resolution_clock::now();
    list.push_front(x);
    auto end = std::chrono::high_resolution_clock::now();
    auto duration =
        std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
    std::cout << "To insert to the front of the list it took "
              << duration.count() << "ns" << std::endl;
  }

  void toBack(int x) {
    auto start = std::chrono::high_resolution_clock::now();
    list.push_back(x);
    auto end = std::chrono::high_resolution_clock::now();
    auto duration =
        std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
    std::cout << "To insert to the back of the list it took "
              << duration.count() << "ns" << std::endl;
  }
};

class vectorClass {
 private:
  std::vector<int> vector;

 public:
  vectorClass() : vector(10000) { vector.reserve(10100); };

  void toFront(int x) {
    auto start = std::chrono::high_resolution_clock::now();
    vector.insert(vector.begin(), x);
    auto end = std::chrono::high_resolution_clock::now();
    auto duration =
        std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
    std::cout << "To insert to the front of the vector it took "
              << duration.count() << "ns" << std::endl;
  }

  void toBack(int x) {
    auto start = std::chrono::high_resolution_clock::now();
    vector.push_back(x);
    auto end = std::chrono::high_resolution_clock::now();
    auto duration =
        std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
    std::cout << "To insert to the back of the vector it took "
              << duration.count() << "ns" << std::endl;
  }

  void accessMiddle() {
    auto start = std::chrono::high_resolution_clock::now();
    int middleElement = (vector[vector.size() / 2]);
    auto end = std::chrono::high_resolution_clock::now();
    auto duration =
        std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
    std::cout << "To access the middle element of a vector it took "
              << duration.count() << "ns" << std::endl;
  }
};

int main() {
  listClass list;
  vectorClass vector;
  list.toBack(9);
  vector.toBack(9);
  list.toFront(112);
  vector.toFront(112);
  vector.accessMiddle();
  return 0;
}