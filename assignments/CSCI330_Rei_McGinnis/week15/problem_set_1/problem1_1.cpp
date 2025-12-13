#include <iostream>
#include <string>

int main() {
  // TODO: Complete these string operations

  // 1. Create a string with your name
  std::string name = "Rei";

  // 2. Create a greeting by concatenating "Hello, " with your name
  std::string greeting = "Hello, " + name;

  // 3. Add an exclamation mark at the end
  /* your code here */
  greeting += "!";

  // 4. Print the length of the greeting
  std::cout << "Length: " << greeting.length() << std::endl;

  // 5. Print the first and last characters
  std::cout << "First: " << greeting[0] << std::endl;
  std::cout << "Last: " << greeting[greeting.length() - 1] << std::endl;

  // 6. Convert to uppercase (you'll need to look this up!)
  /* your code here */;
  /* your code here */
  for (int i = 0; i < greeting.length(); i++) {
    greeting[i] = toupper(greeting[i]);
  }
  std::cout << greeting << std::endl;
  return 0;
}