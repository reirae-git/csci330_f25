#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
  std::map<std::string, int> wordCount;
  std::vector<std::string> words = {"apple",  "banana", "apple",
                                    "cherry", "banana", "apple"};
  for (const auto& word : words) {
    wordCount[word]++;
  }
  std::cout << "Word frequencies\n";
  for (const auto& pair : wordCount) {
    std::cout << pair.first << ": " << pair.second << "\n";
  }

  std::string mostCommon;
  int maxCount = 0;

  for (const auto& pair : wordCount) {
    if (pair.second > maxCount) {
      maxCount = pair.second;
      mostCommon = pair.first;
    }
  }

  std::cout << "Most common word was " << mostCommon << ", appearing "
            << maxCount << " times\n";

  return 0;
}