/* Requirements:
1. Read words from user input (or a string) until "quit"
2. Use `std::map<std::string, int>` to count word frequencies
3. Display all words and their counts in alphabetical order
4. Find and display the most frequent word

**Python Equivalent**:
```python
from collections import Counter
words = ["apple", "banana", "apple", "cherry", "banana", "apple"]
counter = Counter(words)
most_common = counter.most_common(1) */

#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <vector>

int main() {
  std::map<std::string, int> wordCount;
  std::string word;

  std::cout << "Enter words (type 'quit' to stop):" << std::endl;
  while (true) {
    std::cin >> word;
    if (word == "quit") {
      break;
    }
    ++wordCount[word];
  }

  std::cout << "\nWord Frequencies:" << std::endl;
  for (const auto& pair : wordCount) {
    std::cout << pair.first << ": " << pair.second << std::endl;
  }

  std::string mostFrequentWord;
  int maxCount = 0;
  for (const auto& pair : wordCount) {
    if (pair.second > maxCount) {
      maxCount = pair.second;
      mostFrequentWord = pair.first;
    }
  }

  if (!mostFrequentWord.empty()) {
    std::cout << "\nMost Frequent Word: " << mostFrequentWord
              << " (Count: " << maxCount << ")" << std::endl;
  } else {
    std::cout << "\nNo words were entered." << std::endl;
  }

  return 0;
}