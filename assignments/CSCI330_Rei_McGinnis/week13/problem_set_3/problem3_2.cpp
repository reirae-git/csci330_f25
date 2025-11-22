#include <functional>
#include <iostream>
#include <string>
#include <unordered_set>

struct Student {
  std::string name;
  int id;
  std::string major;

  bool operator==(const Student& other) const {
    return name == other.name && id == other.id && major == other.major;
  }
  void print() const {
    std::cout << name << " (" << id << ") MAJOR: " << major;
  }
};

struct StudentHash {
  std::size_t operator()(const Student& s) const {
    std::size_t h1 = std::hash<std::string>{}(s.name);
    std::size_t h2 = std::hash<int>{}(s.id);
    std::size_t h3 = std::hash<std::string>{}(s.major);
    return (h1 ^ (h2 << 1) ^ (h3 << 1));
  }
};

int main() {
  std::unordered_set<Student, StudentHash> students;
  Student s1 = {"alice wonderland", 101, "Computer Science"};
  Student s2 = {"bob dylan", 102, "Mathematics"};
  Student s3 = {"joan arc", 103, "Physics"};
  students.insert(s1);
  students.insert(s2);
  students.insert(s3);
  Student s4 = {"alice wonderland", 104, "Biology"};  // Same name as s1
  Student s5 = {"alice wonderland", 101,
                "Computer Science"};  // same everything as s1
  auto result1 = students.insert(s4);
  auto result2 = students.insert(s5);
  std::cout << "Trying to add another 'alice wonderland' (ID 104): "
            << (result1.second ? "SUCCESS" : "DUPLICATE") << std::endl;
  std::cout << "Trying to add another 'alice wonderland' (ID 101): "
            << (result2.second ? "SUCCESS" : "DUPLICATE") << std::endl;
  std::cout << "Set size: " << students.size() << std::endl;
}