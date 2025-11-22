
#include <chrono>
#include <iomanip>
#include <iostream>
#include <map>
#include <random>
#include <unordered_map>

using namespace std;
using namespace chrono;

int main() {
  const int NUM_INSERTIONS = 100000;
  const int NUM_LOOKUPS = 10000;
  random_device rd;
  mt19937 gen(rd());
  uniform_int_distribution<int> dist(1, 1000000);
  cout << "Generating " << NUM_INSERTIONS << " random integers..." << endl;
  vector<int> randomInts(NUM_INSERTIONS);
  for (int i = 0; i < NUM_INSERTIONS; i++) {
    randomInts[i] = dist(gen);
  }
  vector<int> lookupKeys(NUM_LOOKUPS);
  for (int i = 0; i < NUM_LOOKUPS; i++) {
    lookupKeys[i] = dist(gen);
  }
  std::cout << "std::map vs std::unordered_map" << endl;
  map<int, int> orderedMap;

  auto start = high_resolution_clock::now();
  for (int i = 0; i < NUM_INSERTIONS; i++) {
    orderedMap[randomInts[i]] = i;
  }
  auto end = high_resolution_clock::now();
  auto mapInsertTime = duration_cast<milliseconds>(end - start).count();

  start = high_resolution_clock::now();
  int mapFound = 0;
  for (int i = 0; i < NUM_LOOKUPS; i++) {
    if (orderedMap.find(lookupKeys[i]) != orderedMap.end()) {
      mapFound++;
    }
  }
  end = high_resolution_clock::now();
  auto mapLookupTime = duration_cast<microseconds>(end - start).count();
  unordered_map<int, int> hashMap;

  start = high_resolution_clock::now();
  for (int i = 0; i < NUM_INSERTIONS; i++) {
    hashMap[randomInts[i]] = i;
  }
  end = high_resolution_clock::now();
  auto umapInsertTime = duration_cast<milliseconds>(end - start).count();

  start = high_resolution_clock::now();
  int umapFound = 0;
  for (int i = 0; i < NUM_LOOKUPS; i++) {
    if (hashMap.find(lookupKeys[i]) != hashMap.end()) {
      umapFound++;
    }
  }
  end = high_resolution_clock::now();
  auto umapLookupTime = duration_cast<microseconds>(end - start).count();
  cout << "INSERTION SPPED (" << NUM_INSERTIONS << " elements):" << endl;
  cout << "  std::map:            " << setw(6) << mapInsertTime << " ms"
       << endl;
  cout << "  std::unordered_map:  " << setw(6) << umapInsertTime << " ms"
       << endl;
  cout << "  Speedup:             " << fixed << setprecision(2)
       << (double)mapInsertTime / umapInsertTime << "x faster" << endl;

  cout << "LOOKUP SPEED (" << NUM_LOOKUPS << " searches):" << endl;
  cout << "  std::map:            " << setw(6) << mapLookupTime << " μs"
       << endl;
  cout << "  std::unordered_map:  " << setw(6) << umapLookupTime << " μs"
       << endl;
  cout << "  Speedup:             " << fixed << setprecision(2)
       << (double)mapLookupTime / umapLookupTime << "x faster" << endl;
}