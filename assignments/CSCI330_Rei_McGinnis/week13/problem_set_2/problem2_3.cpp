#include <iostream>
#include <map>
#include <set>
#include <string>

class StudentClass {
 private:
  std::map<int, std::string> studentIds;
  std::map<std::string, double> studentGPAs;
  std::set<std::string> honorRoll;

  void checkHonors(std::string name, double gpa) {
    if (gpa >= 3.5) {
      honorRoll.insert(name);
    }
  }

 public:
  void addStudent(int id, std::string name, double gpa) {
    if (studentIds.count(id)) {
      throw std::invalid_argument(
          "You cannot input an ID that is already in use to create a student.");
      return;
    }
    studentIds[id] = name;
    studentGPAs[name] = gpa;
    checkHonors(name, gpa);
  }

  double GPAByID(int id) {
    if (studentIds.count(id)) {
      return studentGPAs[studentIds[id]];
    }
    throw new std::invalid_argument(
        "You cannot input an ID that doesn't exist for GPA by ID");
    return -1;
  }

  void displayHonorRoll() {
    std::cout << "{ ";
    for (std::string student : honorRoll) {
      std::cout << student << " ";
    }
    std::cout << "}" << std::endl;
  }

  void displayAllStudents() {
    std::cout << "Displaying all students: \n";
    for (const auto& pair : studentIds) {
      std::cout << pair.second << " (" << pair.first
                << ") GPA: " << studentGPAs[pair.second] << std::endl;
    }
  }
};

int main() {
  StudentClass studentRegistry;
  studentRegistry.addStudent(1, "felix newman", 3.0);
  studentRegistry.addStudent(2, "kylie cartman", 3.6);
  studentRegistry.addStudent(3, "joanne smith", 2.4);
  studentRegistry.displayHonorRoll();
  std::cout << studentRegistry.GPAByID(2) << std::endl;
  studentRegistry.displayAllStudents();
}
