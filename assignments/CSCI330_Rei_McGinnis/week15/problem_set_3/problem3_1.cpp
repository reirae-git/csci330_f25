#include <iostream>
#include <sstream>
#include <string>

class StringCompressor {
 public:
  std::string run_length_encode(const std::string& input) {
    // TODO: Implement run-length encoding
    // Example: "aaabbc" -> "a3b2c1"
    // Example: "abcd" -> "a1b1c1d1" (or return original if not shorter)

    /* your code here */

    std::ostringstream oss;
    int count = 1;
    for (int i = 1; i < input.length(); i++) {
      if (input[i] == input[i - 1]) {
        count++;
      } else {
        oss << input[i - 1] << count;
        count = 1;
      }
    }
    oss << input[input.length() - 1] << count;
    std::string encoded = oss.str();
    return encoded.length() < input.length() ? encoded : input;
  }

  std::string run_length_decode(const std::string& encoded) {
    // TODO: Decode run-length encoded string
    // Example: "a3b2c1" -> "aaabbc"

    /* your code here */

    std::ostringstream oss;
    for (int i = 0; i < encoded.length(); i += 2)
      for (int j = 0; j < encoded[i + 1] - '0'; j++) oss << encoded[i];
    return oss.str();
  }

  std::string remove_duplicates(const std::string& input) {
    // TODO: Remove consecutive duplicate characters
    // Example: "aaabbbccc" -> "abc"
    // Example: "abccba" -> "abcba"

    /* your code here */

    std::ostringstream oss;
    oss << input[0];
    for (int i = 1; i < input.length(); i++)
      if (input[i] != input[i - 1]) oss << input[i];
    return oss.str();
  }
};

int main() {
  StringCompressor compressor;

  std::string test1 = "aaabbbccc";
  std::string test2 = "abcdef";
  std::string test3 = "aabbcc";

  std::cout << "Original: " << test1 << std::endl;
  std::string encoded1 = compressor.run_length_encode(test1);
  std::cout << "Encoded: " << encoded1 << std::endl;
  std::cout << "Decoded: " << compressor.run_length_decode(encoded1)
            << std::endl;

  std::cout << "\nDuplicate removal:" << std::endl;
  std::cout << test1 << " -> " << compressor.remove_duplicates(test1)
            << std::endl;
  std::cout << "abccba -> " << compressor.remove_duplicates("abccba")
            << std::endl;

  return 0;
}