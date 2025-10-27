#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

class FileProcessor {
 private:
  std::ifstream file;
  std::string filename;

 public:
  // TODO: Constructor - acquire resource (open file)
  FileProcessor(const std::string& filename) {
    // TODO: Open file and handle errors
    this->filename = filename;
    file.open(filename);
    if (!file.is_open()) {
      throw std::runtime_error("Could not load file");
    }
  }

  // TODO: Destructor - release resource (close file)
  ~FileProcessor() {
    if (file.is_open()) {
      file.close();
    }
  }

  // TODO: Delete copy constructor and assignment (RAII best practice)
  FileProcessor(const FileProcessor&) = delete;
  FileProcessor& operator=(const FileProcessor&) = delete;

  int count_lines() {
    // TODO: Count lines in file
    // TODO: Reset file position after counting
    int i = 0;
    std::string tempString;
    while (getline(file, tempString)) {
      i++;
    }
    file.clear();
    file.seekg(0, std::ios::beg);
    return i;
  }

  int count_words() {
    // TODO: Count words in file
    int i = 0;
    std::string tempString;
    while (file >> tempString) {
      i++;
    }
    file.clear();
    file.seekg(0, std::ios::beg);
    return i;
  }

  int count_characters() {
    char ch;
    int i = 0;
    while (file.get(ch)) {
      i++;
    }
    file.clear();
    file.seekg(0, std::ios::beg);
    return i;
  }
};

// Test function that demonstrates RAII even with exceptions
void test_file_processing(const std::string& filename) {
  try {
    FileProcessor processor(filename);

    std::cout << "Lines: " << processor.count_lines() << std::endl;
    std::cout << "Words: " << processor.count_words() << std::endl;
    std::cout << "Characters: " << processor.count_characters() << std::endl;

    // Simulate an exception
    if (processor.count_lines() > 100) {
      throw std::runtime_error("File too large!");
    }

  } catch (const std::exception& e) {
    std::cout << "Error: " << e.what() << std::endl;
  }
}

int main() {
  // TODO: Create a test file or use existing file
  // TODO: Test with valid and invalid filenames
  // TODO: Demonstrate RAII behavior
  test_file_processing("text.txt");
  test_file_processing("ade");
  return 0;
}