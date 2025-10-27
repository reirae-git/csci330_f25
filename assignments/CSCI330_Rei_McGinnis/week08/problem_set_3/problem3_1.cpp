#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
// Custom exception classes
class StudentNotFoundException : public std::runtime_error {
 public:
  StudentNotFoundException(const std::string& message)
      : std::runtime_error(message) {}
};

class InvalidGradeException : public std::invalid_argument {
 public:
  InvalidGradeException(const std::string& message)
      : std::invalid_argument(message) {}
};

// Student class
class Student {
 private:
  int id;
  std::string name;
  std::vector<double> grades;

 public:
  // TODO: Implement constructors
  Student(int id, const std::string& name) : id(id), name(name) {}

  // TODO: Implement getters
  int get_id() const { return id; }
  const std::string& get_name() const { return name; }

  // TODO: Implement grade management with validation
  void add_grade(double grade) {
    if (grade < 0) {
      throw InvalidGradeException("Grade less than 0");
    } else if (grade > 100) {
      throw InvalidGradeException("Grade greater than 100");
    }
    grades.push_back(grade);
    // TODO: Validate grade (0-100)
    // TODO: Throw InvalidGradeException if invalid
  }

  std::string get_grades() const {
    std::stringstream output;
    for (double grade : grades) {
      output << std::fixed << std::setprecision(2) << grade << " ";
    }
    return output.str();
  }

  double calculate_gpa() const {
    if (grades.size() == 0) {
      throw std::runtime_error(
          "Division by zero: too few grades to calculate GPA");
    }
    double gpa = 0;
    for (double grade : grades) {
      gpa += grade;
    }
    return (gpa / grades.size());
    // TODO: Calculate GPA
    // TODO: Handle empty grades vector
  }

  // TODO: Implement display method
  void display() const {
    std::cout << "Student: " << name << " (" << id
              << ") GPA: " << calculate_gpa() << "\n";
  }
};

// RAII File Manager
class StudentFileManager {
 private:
  std::string filename;

 public:
  StudentFileManager(const std::string& filename) : filename(filename) {}

  // TODO: Implement save_students with RAII file handling
  void save_students(const std::vector<Student>& students) {
    std::ofstream outputStream;
    outputStream.open(filename);
    for (Student student : students) {
      outputStream << student.get_name() << "\n"
                   << student.get_id() << "\n"
                   << student.get_grades() << "\n\n";
    }
  }

  // TODO: Implement load_students with RAII file handling
  std::vector<Student> load_students() {
    std::ifstream ifstream;
    ifstream.open(filename);
    std::string tempString;
    int i = 0;
    std::string name;
    int id;
    size_t index = 0;
    while (getline(ifstream, tempString)) {
      i++;
      if (i == 1) {
        name = tempString;
      }
      if (i == 2) {
        id = std::stoi(tempString);
      }
      if (i == 3) {
        Student student = Student(id, name);
        index = tempString.find(" ");
        while (index != std::string::npos) {
          student.add_grade(std::stod(tempString.substr(index, 5)));
          size_t oldIndex = index;
          index = tempString.find(" ", oldIndex + 1);
        }
      }
      if (i == 4) {
        i = 0;
      }
    }
    // TODO: Use RAII for file operations
    // TODO: Handle file exceptions
    // TODO: Return loaded students
    return {};
  }
};

// Main application class
class StudentManagementSystem {
 private:
  std::vector<Student> students;
  StudentFileManager file_manager;

 public:
  StudentManagementSystem(const std::string& data_file)
      : file_manager(data_file) {
    try {
      students = file_manager.load_students();
    } catch (const std::exception& e) {
      std::cout << "Warning: Could not load existing data: " << e.what()
                << std::endl;
    }
  }

  ~StudentManagementSystem() {
    try {
      file_manager.save_students(students);
    } catch (const std::exception& e) {
      std::cout << "Warning: Could not save data: " << e.what() << std::endl;
    }
  }

  void run() {
    int choice;

    do {
      display_menu();
      std::cout << "Enter choice: ";

      if (!(std::cin >> choice)) {
        // TODO: Handle invalid input
        std::cin.clear();  // Clear the error
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(),
                        '\n');  // Skip bad input
        std::cout << "Invalid input. Please enter a number.\n";
        continue;
      }

      try {
        switch (choice) {
          case 1:
            add_student();
            break;
          case 2:
            remove_student();
            break;
          case 3:
            search_student();
            break;
          case 4:
            display_all_students();
            break;
          case 5:
            add_grade_to_student();
            break;
          case 0:
            std::cout << "Goodbye!" << std::endl;
            break;
          default:
            std::cout << "Invalid choice!" << std::endl;
        }
      } catch (const StudentNotFoundException& e) {
        std::cout << "Student Error: " << e.what() << std::endl;
      } catch (const InvalidGradeException& e) {
        std::cout << "Grade Error: " << e.what() << std::endl;
      } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
      }

    } while (choice != 0);
  }

 private:
  void display_menu() {
    std::cout << "\n=== Student Management System ===" << std::endl;
    std::cout << "1. Add Student" << std::endl;
    std::cout << "2. Remove Student" << std::endl;
    std::cout << "3. Search Student" << std::endl;
    std::cout << "4. Display All Students" << std::endl;
    std::cout << "5. Add Grade to Student" << std::endl;
    std::cout << "0. Exit" << std::endl;
  }

  // TODO: Implement menu functions
  void add_student() {
    int id;
    std::string name;
    do {
      std::cout << "Input an ID for the student (0-9999): ";
      std::cin >> id;
    } while (id < 0 || id > 9999);
    std::cout << "Input a name for the student: ";
    std::cin >> name;
    students.push_back(Student(id, name));
  }
  void remove_student() {
    std::cout << "Input an ID to remove (0-9999): ";
    int id;
    std::cin >> id;
    for (int i = 0; i < students.size(); i++) {
      if (students[i].get_id() == id) {
        students.erase(students.begin() + i);
        return;
      }
    }
    throw StudentNotFoundException("Student with that ID could not be found");
  }
  void search_student() {
    std::cout << "Input an ID to search (0-9999): ";
    int id;
    std::cin >> id;
    Student* student = find_student_by_id(id);
    if (student == nullptr) {
      return;
    }
    student->display();
  }
  void display_all_students() {
    for (Student student : students) {
      student.display();
    }
  }
  void add_grade_to_student() {
    std::cout << "Input an ID to add a grade to (0-9999): ";
    int id;
    std::cin >> id;
    Student* student = find_student_by_id(id);
    if (student == nullptr) {
      return;
    }
    int grade;
    std::cout << "Input a grade to give to that student: ";
    std::cin >> grade;
    student->add_grade(grade);
  }

  // TODO: Helper function to find student by ID
  Student* find_student_by_id(int id) {
    for (int i = 0; i < students.size(); i++) {
      if (students[i].get_id() == id) {
        return &students[i];
      }
    }
    throw StudentNotFoundException("Student with that ID could not be found");
    return nullptr;
  }
};

int main() {
  try {
    StudentManagementSystem system("students.txt");
    system.run();
  } catch (const std::exception& e) {
    std::cout << "Fatal error: " << e.what() << std::endl;
    return 1;
  }

  return 0;
}