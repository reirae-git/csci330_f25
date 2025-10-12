#include <iostream>
using namespace std;

template <typename T>
class Calculator {
 private:
  T value;

 public:
  Calculator(T initial) : value(initial) {}

  void add(T amount) { value += amount; }

  void print() { cout << "Result: " << value << endl; }

  // Bug 1: Missing template syntax in method definition outside class
  T getValue();
};

template <typename T>
T Calculator<T>::getValue() {  // This line has errors
  return value;
}

// Wasnt implementing comparable type or a template so it wasnt showing T as a
// type

// Bug 2: Trying to use undefined operation
template <typename T>
void processValue(T val) {
  val.doSomething();  // Not all types have this method
}

// int just didnt have doSomething method so we need to specialize it

template <>
void processValue<int>(int val) {
  cout << "Processing int: " << val << endl;
}

int main() {
  Calculator<int> calc(10);
  calc.add(5);
  calc.print();
  cout << "Final value: " << calc.getValue() << endl;

  // Bug 3: This will cause compilation error
  processValue(42);  // int doesn't have doSomething()

  return 0;
}