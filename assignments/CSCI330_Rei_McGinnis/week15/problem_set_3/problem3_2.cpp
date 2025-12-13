#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

class FuzzyMatcher {
 public:
  int levenshtein_distance(const std::string& s1, const std::string& s2) {
    // TODO: Calculate edit distance between two strings
    // (insertions, deletions, substitutions needed to transform s1 to s2)

    /* your code here */

    std::vector<std::vector<int>> dp(s1.size() + 1,
                                     std::vector<int>(s2.size() + 1, 0));
    for (int i = 0; i <= s1.size(); ++i) {
      dp[i][0] = i;
    }
    for (int j = 0; j <= s2.size(); ++j) {
      dp[0][j] = j;
    }
    for (int i = 1; i <= s1.size(); ++i) {
      for (int j = 1; j <= s2.size(); ++j) {
        int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;
        dp[i][j] = std::min(
            {dp[i - 1][j] + 1, dp[i][j - 1] + 1, dp[i - 1][j - 1] + cost});
      }
    }
    return dp[s1.size()][s2.size()];
  }

  double similarity_ratio(const std::string& s1, const std::string& s2) {
    // TODO: Calculate similarity ratio (0.0 to 1.0)
    // 1.0 = identical, 0.0 = completely different
    // Formula: 1.0 - (edit_distance / max(len1, len2))

    /* your code here */

    int edit_distance = levenshtein_distance(s1, s2);
    int max_length = std::max(s1.size(), s2.size());
    return 1.0 - static_cast<double>(edit_distance) / max_length;
  }

  std::vector<std::string> find_similar(
      const std::string& query, const std::vector<std::string>& candidates,
      double threshold = 0.6) {
    // TODO: Find all candidates with similarity >= threshold

    /* your code here */

    std::vector<std::string> result;
    for (const auto& candidate : candidates) {
      if (similarity_ratio(query, candidate) >= threshold) {
        result.push_back(candidate);
      }
    }
    return result;
  }

  bool contains_pattern(const std::string& text, const std::string& pattern) {
    // TODO: Check if pattern exists allowing for * (any characters) wildcards
    // Example: pattern "he*o" matches "hello", "hero", "helllo"

    /* your code here */

    int text_len = text.size();
    int pattern_len = pattern.size();
    if (pattern_len == 0) return text_len == 0;
    if (text_len == 0) return pattern_len == 0;
    if (pattern[0] == '*') {
      return contains_pattern(text, pattern.substr(1)) ||
             (text_len > 0 && contains_pattern(text.substr(1), pattern));
    }
    if (pattern[0] == '?' || pattern[0] == text[0]) {
      return contains_pattern(text.substr(1), pattern.substr(1));
    }
    return false;
  }
};

int main() {
  FuzzyMatcher matcher;

  std::cout << "Edit distance between 'kitten' and 'sitting': "
            << matcher.levenshtein_distance("kitten", "sitting") << std::endl;

  std::cout << "Similarity ratio: " << matcher.similarity_ratio("hello", "helo")
            << std::endl;

  std::vector<std::string> words = {"hello", "world", "help",
                                    "hero",  "hell",  "welcome"};
  auto similar = matcher.find_similar("hello", words, 0.6);

  std::cout << "Words similar to 'hello':" << std::endl;
  for (const auto& word : similar) {
    std::cout << "  " << word
              << " (similarity: " << matcher.similarity_ratio("hello", word)
              << ")" << std::endl;
  }

  // Test pattern matching
  std::cout << "\nPattern matching:" << std::endl;
  std::cout << "he*o matches hello: "
            << (matcher.contains_pattern("hello", "he*o") ? "Yes" : "No")
            << std::endl;
  std::cout << "he*o matches world: "
            << (matcher.contains_pattern("world", "he*o") ? "Yes" : "No")
            << std::endl;

  return 0;
}