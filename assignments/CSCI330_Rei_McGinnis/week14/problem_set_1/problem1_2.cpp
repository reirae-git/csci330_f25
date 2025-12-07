/*
1. Create a `std::vector<std::string>` for student names
2. Implement functions to:
   - Add a student name to the end
   - Insert a student name at a specific position
   - Remove a student by name (use `std::find` and `erase`)
   - Display all students with their positions
*/

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

class StudentRoster {
 private:
  std::vector<std::string> students;

 public:
  void addStudent(const std::string& name) { students.push_back(name); }
  void insertStudent(const std::string& name, size_t position) {
    if (position <= students.size()) {
      students.insert(students.begin() + position, name);
    } else {
      std::cout << "Position out of bounds." << std::endl;
    }
  }
  void removeStudent(const std::string& name) {
    auto it = std::find(students.begin(), students.end(), name);
    if (it != students.end()) {
      students.erase(it);
    } else {
      std::cout << "Student not found." << std::endl;
    }
  }
  void displayStudents() const {
    for (size_t i = 0; i < students.size(); ++i) {
      std::cout << i << ": " << students[i] << std::endl;
    }
  }
};