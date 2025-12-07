/*
1. Use `std::map<int, std::string>` for student ID to name mapping
2. Use `std::map<std::string, double>` for student name to GPA mapping
3. Use `std::set<std::string>` for honor roll students (GPA >= 3.5)
4. Implement functions to:
   - Add a student with ID, name, and GPA
   - Find a student's GPA by ID
   - List all honor roll students
   - Display all students with their information
*/

#include <iostream>
#include <map>
#include <set>
#include <string>

class StudentDatabase {
 private:
  std::map<int, std::string> idToName;
  std::map<std::string, double> nameToGPA;
  std::set<std::string> honorRoll;

 public:
  void addStudent(int id, const std::string& name, double gpa) {
    idToName[id] = name;
    nameToGPA[name] = gpa;
    if (gpa >= 3.5) {
      honorRoll.insert(name);
    }
  }

  double findGPAByID(int id) const {
    auto it = idToName.find(id);
    if (it != idToName.end()) {
      const std::string& name = it->second;
      auto gpaIt = nameToGPA.find(name);
      if (gpaIt != nameToGPA.end()) {
        return gpaIt->second;
      }
    }
    return -1.0;  // Indicate not found
  }

  void listHonorRollStudents() const {
    std::cout << "Honor Roll Students:" << std::endl;
    for (const auto& name : honorRoll) {
      std::cout << name << std::endl;
    }
  }

  void displayAllStudents() const {
    std::cout << "All Students:" << std::endl;
    for (const auto& pair : idToName) {
      int id = pair.first;
      const std::string& name = pair.second;
      double gpa = nameToGPA.at(name);
      std::cout << "ID: " << id << ", Name: " << name << ", GPA: " << gpa
                << std::endl;
    }
  }
};

int main() {
  StudentDatabase db;
  db.addStudent(101, "Alice", 3.8);
  db.addStudent(102, "Bob", 3.2);
  db.addStudent(103, "Charlie", 3.6);

  db.displayAllStudents();

  int searchID = 102;
  double gpa = db.findGPAByID(searchID);
  if (gpa >= 0.0) {
    std::cout << "GPA of student with ID " << searchID << ": " << gpa
              << std::endl;
  } else {
    std::cout << "Student with ID " << searchID << " not found." << std::endl;
  }

  db.listHonorRollStudents();

  return 0;
}