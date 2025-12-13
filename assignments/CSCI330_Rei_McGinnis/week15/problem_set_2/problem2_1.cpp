#include <iostream>
#include <sstream>
#include <string>
#include <vector>

class CSVParser {
 public:
  std::vector<std::string> parse_line(const std::string& line) {
    // TODO: Parse CSV line handling:
    // - Basic comma separation
    // - Quoted fields (may contain commas)
    // - Escaped quotes within fields

    /* your code here */

    std::vector<std::string> fields;
    std::istringstream iss(line);
    std::string field;
    while (std::getline(iss, field, ',')) {
      fields.push_back(field);
    }
    return fields;
  }

  void print_parsed(const std::vector<std::string>& fields) {
    for (size_t i = 0; i < fields.size(); ++i) {
      std::cout << "Field " << i << ": '" << fields[i] << "'" << std::endl;
    }
  }
};

int main() {
  CSVParser parser;

  // Test cases
  std::string simple = "John,Doe,30,Engineer";
  std::string quoted = "John,\"Doe, Jr.\",30,\"Software Engineer\"";
  std::string escaped = "John,\"He said \"\"Hello\"\"\",30,Engineer";

  std::cout << "Simple CSV:" << std::endl;
  parser.print_parsed(parser.parse_line(simple));

  std::cout << "\nQuoted CSV:" << std::endl;
  parser.print_parsed(parser.parse_line(quoted));

  return 0;
}