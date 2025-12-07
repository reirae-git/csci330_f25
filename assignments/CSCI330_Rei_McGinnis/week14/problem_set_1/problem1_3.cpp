/*
1. Creates both a `std::vector<int>` and `std::list<int>` with 10,000 elements
2. Measures time for:
   - Adding elements to the front (hint: use `insert()` for vector)
   - Adding elements to the back
   - Accessing the middle element (only possible with vector)
3. Reports which container is faster for each operation
*/

#include <chrono>
#include <iostream>
#include <list>
#include <vector>

void timeVectorInsertFront(std::vector<int>& vec) {
  vec.reserve(vec.size() + 1);  // Prevent reallocation during timing
  auto start = std::chrono::high_resolution_clock::now();
  vec.insert(vec.begin(), 0);
  auto end = std::chrono::high_resolution_clock::now();
  auto duration =
      std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
  std::cout << "Vector insert front time: " << duration.count()
            << " nanoseconds" << std::endl;
}
void timeListInsertFront(std::list<int>& lst) {
  auto start = std::chrono::high_resolution_clock::now();
  lst.push_front(0);
  auto end = std::chrono::high_resolution_clock::now();
  auto duration =
      std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
  std::cout << "List insert front time: " << duration.count() << " nanoseconds"
            << std::endl;
}
void timeVectorInsertBack(std::vector<int>& vec) {
  vec.reserve(vec.size() + 1);
  auto start = std::chrono::high_resolution_clock::now();
  vec.push_back(0);
  auto end = std::chrono::high_resolution_clock::now();
  auto duration =
      std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
  std::cout << "Vector insert back time: " << duration.count() << " nanoseconds"
            << std::endl;
}
void timeListInsertBack(std::list<int>& lst) {
  auto start = std::chrono::high_resolution_clock::now();
  lst.push_back(0);
  auto end = std::chrono::high_resolution_clock::now();
  auto duration =
      std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
  std::cout << "List insert back time: " << duration.count() << " nanoseconds"
            << std::endl;
}
void timeVectorAccessMiddle(const std::vector<int>& vec) {
  auto start = std::chrono::high_resolution_clock::now();
  volatile int middle = vec[vec.size() / 2];
  auto end = std::chrono::high_resolution_clock::now();
  auto duration =
      std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
  std::cout << "Vector access middle time: " << duration.count()
            << " nanoseconds" << std::endl;
}

int main() {
  const int elements = 10000;
  std::vector<int> vec(elements);
  std::list<int> lst(elements);

  timeVectorInsertFront(vec);
  timeListInsertFront(lst);

  timeVectorInsertBack(vec);
  timeListInsertBack(lst);

  timeVectorAccessMiddle(vec);

  return 0;
}