#include <cstring>
#include <iostream>

template <typename Type>
class ResourceManager {
 public:
  int size;
  Type* thisArray;
  ResourceManager(Type startingArray[], int size) {
    thisArray = new Type[size];
    for (int i = 0; i < size; i++) {
      thisArray[i] = startingArray[i];
    }
    this->size = size;
  }
  void append(Type appendValue) {
    Type* copy = copyArray();
    delete[] thisArray;
    size++;
    thisArray = new Type[size];
    for (int i = 0; i < size; i++) {
      if (i != size - 1) {
        thisArray[i] = copy[i];
      } else {
        thisArray[i] = appendValue;
      }
    }
    delete[] copy;
  }
  ResourceManager* copy() {
    ResourceManager* copy = new ResourceManager(thisArray, size);
    return copy;
  }
  void printArray() {
    if (size == 0) {
      printf("{}");
      return;
    }
    printf("{");
    std::cout << thisArray[0];
    for (int i = 1; i < size; i++) {
      printf(", ");
      std::cout << thisArray[i];
    }
    printf("}\n");
  }
  Type get(int index) {
    if (index >= size) {
      printf("Error: Out of Bounds\n");
      return Type{};
    } else {
      return thisArray[index];
    }
  }
  int getSize() { return size; }
  ~ResourceManager() { delete[] thisArray; }

 private:
  Type* copyArray() {
    Type* newArray = new Type[size];
    for (int i = 0; i < size; i++) {
      newArray[i] = thisArray[i];
    }
    return newArray;
  }
};

class Student {
 public:
  char fName[50];
  char lName[50];
  int id;
  double* grades;
  int gradeCount;
  Student() {
    strcpy(fName, "");
    strcpy(lName, "");
    grades = nullptr;
    id = 0;
    gradeCount = 0;
  }
  Student(const char fName[], const char lName[], const double grades[],
          int size) {
    static int idCounter = 1000;
    gradeCount = size;
    strcpy(this->fName, fName);
    strcpy(this->lName, lName);
    this->grades = new double[size];
    for (int i = 0; i < size; i++) {
      this->grades[i] = grades[i];
    }
    idCounter++;
    id = idCounter;
  }
  Student(const Student& other) {
    strcpy(fName, other.fName);
    strcpy(lName, other.lName);
    id = other.id;
    gradeCount = other.gradeCount;
    if (other.grades) {
      grades = new double[gradeCount];
      for (int i = 0; i < gradeCount; i++) {
        grades[i] = other.grades[i];
      }
    } else {
      grades = nullptr;
    }
  }

  Student& operator=(const Student& other) {  // Assignment operator
    if (this != &other) {
      delete[] grades;  // Clean up existing memory
      strcpy(fName, other.fName);
      strcpy(lName, other.lName);
      id = other.id;
      gradeCount = other.gradeCount;
      if (other.grades) {
        grades = new double[gradeCount];
        for (int i = 0; i < gradeCount; i++) {
          grades[i] = other.grades[i];
        }
      } else {
        grades = nullptr;
      }
    }
    return *this;
  }
  void displayInfo() {
    printf("Student: %s %s (#%d)\n", fName, lName, id);
    printf("Grades: {");
    if (gradeCount > 0) {
      for (int i = 0; i < gradeCount; i++) {
        if (i == (gradeCount - 1)) {
          printf("%.2f", grades[i]);
        } else {
          printf("%.2f, ", grades[i]);
        }
      }
    }
    printf("}\n");
  }
  ~Student() { delete[] grades; }
};

class StudentRecords {
 public:
  ResourceManager<Student>* students;
  int studentCount;
  StudentRecords(Student* initialStudents, int count) {
    students = new ResourceManager<Student>(initialStudents, count);
    studentCount = count;
  }
  void addStudent(Student student) {
    students->append(student);
    studentCount++;
  }
  void addStudent(const char* fName, const char* lName, const double grades[],
                  int size) {
    Student* student = new Student(fName, lName, grades, size);
    students->append(*student);
    studentCount++;
    delete student;
  }
  Student getStudent(int index) {
    if (index >= studentCount) {
      printf("Error: Out of Bounds\n");
      return Student{};
    } else {
      return students->get(index);
    }
  }
  void displayStudents() {
    for (int i = 0; i < studentCount; i++) {
      Student currStudent = students->get(i);
      currStudent.displayInfo();
    }
  }
  ~StudentRecords() { delete students; }
};

int main() {
  int myNums[3] = {1, 5, 13};
  ResourceManager<int>* myArr = new ResourceManager<int>(myNums, 3);
  myArr->printArray();
  myArr->append(9);
  myArr->printArray();
  const char* names[3] = {"Jimmy", "Billy", "Bob"};
  ResourceManager<const char*>* nameArr =
      new ResourceManager<const char*>(names, 3);
  nameArr->printArray();
  nameArr->append("Jeremy");
  nameArr->printArray();
  double grades1[3] = {90, 85, 91};
  double grades2[3] = {73, 81, 76};
  Student students[2] = {Student("Bruce", "Wayne", grades1, 3),
                         Student("Clark", "Kent", grades2, 3)};
  StudentRecords* ourSchool = new StudentRecords(students, 2);
  ourSchool->displayStudents();
  double grades3[5] = {99, 94, 89, 92, 94};
  ourSchool->addStudent(Student("Peter", "Parker", grades3, 5));
  ourSchool->displayStudents();
  delete nameArr;
  delete myArr;
  delete ourSchool;
  return 0;

  // note I had AI read my code 20+ times because I couldn't get it to run.
  // I will be honest I used too many resources to be able to cite them all,
  // including claude, w3 schools, google etc
  // still took me roughtly 5 hrs to complete part 1 of resource manager
  // decided to submit after that as this has taken 2x what it was supposed to
  // as in i spent about 8hrs total on these two parts
}