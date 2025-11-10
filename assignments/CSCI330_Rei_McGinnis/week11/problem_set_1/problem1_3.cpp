#include <fstream>
#include <iostream>
#include <memory>
#include <string>

class FileManager {
 private:
  // TODO: Use unique_ptr with custom deleter for FILE*
  std::unique_ptr<FILE, decltype(&std::fclose)> file;

 public:
  // TODO: Implement constructor that opens file
  FileManager(const std::string& filename, const std::string& mode)
      : file((std::fopen(filename.c_str(), mode.c_str())), &std::fclose) {
    if (!file) {
      std::cerr << "Failed to open file: " << filename << std::endl;
    }
  }

  // TODO: Implement write method
  bool write(const std::string& data) {
    if (!file) return false;
    size_t written =
        std::fwrite(data.c_str(), sizeof(char), data.size(), file.get());
    return written == data.size();
  }

  // TODO: Implement read method
  std::string read_line() {
    if (!file) return "";
    char buffer[256];
    if (std::fgets(buffer, sizeof(buffer), file.get()) != nullptr) {
      return std::string(buffer);
    }
    return "";
  }

  // TODO: Implement method to check if file is open
  bool is_open() const { return file != nullptr; }
};

int main() {
  {
    FileManager writer("test.txt", "w");
    if (writer.is_open()) {
      writer.write("Hello, Smart Pointers!\n");
      writer.write("RAII is awesome!\n");
    }
  }  // File automatically closed here

  {
    FileManager reader("test.txt", "r");
    if (reader.is_open()) {
      std::cout << "Line 1: " << reader.read_line();
      std::cout << "Line 2: " << reader.read_line();
    }
  }  // File automatically closed here

  return 0;
}