#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Design 1: Student class
class Student {
 private:
  string name;
  double gpa;

 public:
  Student(const string& name, double gpa) : name(name), gpa(gpa) {}

  // Question: Are these good operator overloads?
  Student operator+(const Student& other) const {
    // "Adding" students by averaging their GPAs?
    return Student(name + " & " + other.name, (gpa + other.gpa) / 2);
  }

  bool operator<(const Student& other) const {
    // Comparing by GPA for sorting
    return gpa < other.gpa;
  }

  Student& operator<<(const string& course) {
    // "Enrolling" student in course?
    cout << name << " enrolled in " << course << endl;
    return *this;
  }

  string get_name() const { return name; }
  double get_gpa() const { return gpa; }
};

// Design 2: BankAccount class
class BankAccount {
 private:
  string account_number;
  double balance;

 public:
  BankAccount(const string& account_number, double initial_balance = 0.0)
      : account_number(account_number), balance(initial_balance) {}

  // Question: Are these good operator overloads?
  BankAccount operator+(double amount) const {
    // Adding money to account
    return BankAccount(account_number, balance + amount);
    // Better to have a deposit method instead
  }

  BankAccount operator-(const BankAccount& other) const {
    // Transferring money between accounts?
    return BankAccount(account_number, balance - other.balance);
    // Better to have a transfer method instead or aswell
  }

  bool operator>(const BankAccount& other) const {
    // Comparing account balances
    return balance > other.balance;
    // Better to have a compareBalance method instead
  }

  double get_balance() const { return balance; }
  string get_account_number() const { return account_number; }
};

// TODO: For each questionable operator overload above, suggest a better
// alternative Write your analysis and improvements here:

/*
Your analysis:

Design 1 (Student class):
- operator+(): [Good/Bad?] Why?
    bad. adding students together is not a natural thing to happen. better to
have a method that would average their grades instead
- operator<(): [Good/Bad?] Why?
    good: can see the pracitcality of being able to compare students by gpa.
Unlike with adding doesn't seem you made a stretch to find a reasonable answer
- operator<<(): [Good/Bad?] Why?
    bad execution, could work, better idea would be to have an enrollInCourse
and use this operator to print their name so printing alive prints "Alice"
- Better alternatives:
    operator+: create a method averageGPAWith(const Student& other)
    operator<: keep as is
    operator<<: overload to print student name instead, create method

Design 2 (BankAccount class):
- operator+(): [Good/Bad?] Why? All of these could be considered bad because
they seem to force an unnatural operation on the class. A deposit method would
be clearer. Could understand + for adding money to balance though but not two
accoutns together.
- operator-(): [Good/Bad?] Why? Also forces an unnatural operation. A transfer
method would make more sense. Also could understand Account - amount to work but
not account-account
- operator>(): [Good/Bad?] Why? Could be considered good/useful as comparing
accounts could be useful in certain scenarios
- Better alternatives:
    operator+: create a method deposit(double amount)
    operator-: create a method transferTo(BankAccount& other, double amount)
    operator>: keep as is
*/

int main() {
  // Test the designs and think about whether they feel natural
  Student alice("Alice", 3.8);
  Student bob("Bob", 3.2);

  // Does this make sense?
  Student combined = alice + bob;
  cout << "Combined student: " << combined.get_name()
       << " with GPA: " << combined.get_gpa() << endl;

  // Does this make sense?
  alice << "Mathematics" << "Physics";

  BankAccount account1("12345", 1000.0);
  BankAccount account2("67890", 500.0);

  // Does this make sense?
  BankAccount after_deposit = account1 + 200.0;
  cout << "After deposit: $" << after_deposit.get_balance() << endl;

  // Does this make sense?
  BankAccount after_transfer = account1 - account2;
  cout << "After transfer: $" << after_transfer.get_balance() << endl;

  return 0;
}