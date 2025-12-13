#include <cctype>
#include <iostream>
#include <map>
#include <string>

class TextAnalyzer {
 private:
  std::string text;

 public:
  TextAnalyzer(const std::string& input) : text(input) {}

  int count_words() {
    int word_count = 0;
    bool in_word = false;
    for (char c : text) {
      if (std::isalpha(c)) {
        if (!in_word) {
          word_count++;
          in_word = true;
        }
      } else {
        in_word = false;
      }
    }
    return word_count;
  }

  int count_sentences() {
    // TODO: Count sentences (ending with . ! ?)
    /* your code here */
    int sentence_count = 0;
    for (char c : text) {
      if (c == '.' || c == '!' || c == '?') {
        sentence_count++;
      }
    }
    return sentence_count;
  }

  std::map<char, int> character_frequency() {
    // TODO: Count frequency of each alphabetic character (case-insensitive)
    /* your code here */
    std::map<char, int> freq;
    for (char c : text) {
      if (std::isalpha(c)) {
        c = std::tolower(c);
        freq[c]++;
      }
    }
    return freq;
  }

  std::string most_common_word() {
    // TODO: Find the most frequently occurring word (case-insensitive)
    /* your code here */
    std::map<std::string, int> word_count;
    std::string word;
    for (char c : text) {
      if (std::isalpha(c)) {
        word += std::tolower(c);
      } else if (!word.empty()) {
        word_count[word]++;
        word.clear();
      }
    }
    if (!word.empty()) {
      word_count[word]++;
    }
    std::string most_common;
    int max_count = 0;
    for (const auto& pair : word_count) {
      if (pair.second > max_count) {
        most_common = pair.first;
        max_count = pair.second;
      }
    }
    return most_common;
  }

  void print_statistics() {
    std::cout << "Words: " << count_words() << std::endl;
    std::cout << "Sentences: " << count_sentences() << std::endl;
    std::cout << "Most common word: " << most_common_word() << std::endl;

    std::cout << "Character frequencies:" << std::endl;
    auto freq = character_frequency();
    for (const auto& pair : freq) {
      std::cout << "  " << pair.first << ": " << pair.second << std::endl;
    }
  }
};

int main() {
  std::string text =
      "The quick brown fox jumps over the lazy dog. "
      "The dog was sleeping in the sun. What a beautiful day!";

  TextAnalyzer analyzer(text);
  analyzer.print_statistics();

  return 0;
}