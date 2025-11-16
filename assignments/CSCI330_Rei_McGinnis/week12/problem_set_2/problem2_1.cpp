#include <cassert>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <variant>

using ConfigValue = std::variant<int, double, std::string, bool>;

class ConfigParser {
 private:
  std::map<std::string, std::string> raw_data;

 public:
  ConfigParser(const std::map<std::string, std::string>& data)
      : raw_data(data) {}

  // Get a configuration value, attempting to parse it as the requested type
  template <typename T>
  std::optional<T> get_value(const std::string& key) {
    auto it = raw_data.find(key);
    if (it == raw_data.end()) {
      return std::nullopt;
    }
    const std::string& value_str = it->second;
    std::istringstream iss(value_str);
    T value;
    if constexpr (std::is_same_v<T, int>) {
      iss >> value;
      if (iss.fail() || !iss.eof()) return std::nullopt;
    } else if constexpr (std::is_same_v<T, double>) {
      iss >> value;
      if (iss.fail() || !iss.eof()) return std::nullopt;
    } else if constexpr (std::is_same_v<T, bool>) {
      if (value_str == "true" || value_str == "1") {
        value = true;
      } else if (value_str == "false" || value_str == "0") {
        value = false;
      } else {
        return std::nullopt;
      }
    } else if constexpr (std::is_same_v<T, std::string>) {
      value = value_str;
    } else {
      return std::nullopt;
    }
    return value;
  }

  // Get a value with a default fallback
  template <typename T>
  T get_value_or(const std::string& key, const T& default_value) {
    auto opt_value = get_value<T>(key);
    if (opt_value.has_value()) {
      return opt_value.value();
    } else {
      return default_value;
    }
  }

  // Get all configuration as a map of ConfigValues
  std::map<std::string, ConfigValue> get_all_parsed() {
    std::map<std::string, ConfigValue> parsed_data;
    for (const auto& [key, value_str] : raw_data) {
      if (auto int_val = get_value<int>(key); int_val.has_value()) {
        parsed_data[key] = int_val.value();
      } else if (auto double_val = get_value<double>(key);
                 double_val.has_value()) {
        parsed_data[key] = double_val.value();
      } else if (auto bool_val = get_value<bool>(key); bool_val.has_value()) {
        parsed_data[key] = bool_val.value();
      } else {
        parsed_data[key] = value_str;
      }
    }
    return parsed_data;
  }
};

int main() {
  std::map<std::string, std::string> config_data = {
      {"port", "8080"},
      {"host", "localhost"},
      {"timeout", "30.5"},
      {"debug", "true"},
      {"invalid_number", "not_a_number"}};
}