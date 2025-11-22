#include <algorithm>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

class StudentRoster {
 private:
  std::vector<std::string> students;

 public:
  void addStudent(const std::string& name) { students.push_back(name); }

  void insertStudent(const std::string& name, size_t position) {
    students.insert(students.begin() + position, name);
  }

  void removeStudent(const std::string& name) {
    students.erase(std::remove(students.begin(), students.end(), name),
                   students.end());
  }

  void displayStudents() const {
    std::cout << "{ ";
    for (const std::string student : students) {
      std::cout << student << " ";
    }
    std::cout << "}";
  }
};
