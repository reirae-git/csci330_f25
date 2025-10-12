#include <iostream>
#include <string>
using namespace std;

template <typename T>
class SimpleArray {
 private:
  T* data;
  size_t array_size;

 public:
  SimpleArray(size_t size) : array_size(size) { data = new T[size]; }

  ~SimpleArray() { delete[] data; }

  void set(size_t index, T value) {
    if (index < array_size) {
      data[index] = value;
    }
  }

  T get(size_t index) const {
    if (index < array_size) {
      return data[index];
    }
    throw out_of_range("Index out of range");
  }

  size_t size() const { return array_size; }

  // Implement the rest of the methods
};

int main() {
  SimpleArray<int> numbers(5);
  numbers.set(0, 100);
  numbers.set(1, 200);
  cout << "numbers[0] = " << numbers.get(0) << endl;
  cout << "Size: " << numbers.size() << endl;

  SimpleArray<string> words(3);
  words.set(0, "apple");
  words.set(1, "banana");
  cout << "words[0] = " << words.get(0) << endl;

  return 0;
}