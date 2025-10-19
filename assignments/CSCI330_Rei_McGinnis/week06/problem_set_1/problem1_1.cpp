#include <iostream>
using namespace std;

int main() {
  int a = 10, b = 20, c = 5;

  // Question 1: What is the value of result1?
  int result1 = a + b * c;
  cout << "result1: " << result1 << endl;
  // my thoughts result should be: 110 because pemdas

  // Question 2: What is the value of result2?
  int result2 = (a + b) * c;
  cout << "result2: " << result2 << endl;
  // my thoughts its 150 because parenthesis always first

  // Question 3: What is the value of result3?
  int result3 = a < b && b > c;
  cout << "result3: " << result3 << endl;
  // my thoughts its gonna be 1 because its the int value of the boolean true

  // Question 4: What is the value of result4?
  bool result4 = a < b || b < c && c > a;
  cout << "result4: " << result4 << endl;
  // my thoughts its 1 because it starts with and then goes to or, since first
  // half is true u dont have to check second

  // Question 5: What are the final values of x and y?
  int x = 5;
  int y = ++x + x++;
  cout << "x: " << x << ", y: " << y << endl;
  // i think x is 7 and y is 12 because the ++ is before on the first one and
  // after on the 2nd.
  //was wrong about the y it is 13 because y is printed after that line was thinking as if it was printing y++.

  return 0;
}