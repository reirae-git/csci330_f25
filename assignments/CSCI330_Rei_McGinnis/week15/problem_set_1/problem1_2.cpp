#include <iostream>
#include <string>

std::string extract_domain(const std::string& email) {
  // TODO: Extract domain from email address
  // Example: "user@example.com" -> "example.com"
  for (size_t i = email.size() - 1; i >= 0; --i) {
    if (email[i] == '@') {
      return email.substr(i + 1);
    }
  }
  return "";
  /* your code here */
}

std::string extract_filename(const std::string& path) {
  // TODO: Extract filename from file path
  // Example: "/home/user/documents/file.txt" -> "file.txt"
  std::string returnString;
  for (size_t i = path.size() - 1; i > 0; --i) {
    if (path[i] == '/' || path[i] == '\\') {
      return path.substr(i + 1);
    }
  }
  return "";
  /* your code here */
}

int main() {
  std::string email = "alice.smith@university.edu";
  std::string path = "/home/projects/cpp/main.cpp";

  std::cout << "Domain: " << extract_domain(email) << std::endl;
  std::cout << "Filename: " << extract_filename(path) << std::endl;

  return 0;
}