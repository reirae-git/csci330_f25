#include <iostream>
#include <map>
#include <regex>
#include <string>

class TemplateEngine {
 private:
  std::map<std::string, std::string> variables;

 public:
  void set_variable(const std::string& name, const std::string& value) {
    variables[name] = value;
  }

  std::string render(const std::string& template_text) {
    // TODO: Replace {{variable_name}} with values
    // Example: "Hello {{name}}!" with name="World" -> "Hello World!"

    /* your code here */

    std::string result = template_text;
    std::regex var_regex(R"(\{\{(\w+)\}\})");
    std::smatch match;
    while (std::regex_search(result, match, var_regex)) {
      std::string var_name = match[1].str();
      if (variables.find(var_name) != variables.end()) {
        result.replace(match.position(0), match.length(0), variables[var_name]);
      } else {
        result.replace(match.position(0), match.length(0), "");
      }
    }
    return result;
  }

  std::string render_with_conditionals(const std::string& template_text) {
    // TODO: Handle simple conditionals
    // {{#if variable_name}}text{{/if}} - show text if variable exists and is
    // not empty
    // {{#unless variable_name}}text{{/unless}} - show text if variable doesn't
    // exist or is empty

    /* your code here */

    std::string result = template_text;
    std::regex if_regex(R"(\{\{#if (\w+)\}\}(.*?)\{\{/if\}\})");
    std::regex unless_regex(R"(\{\{#unless (\w+)\}\}(.*?)\{\{/unless\}\})");
    std::smatch match;
    while (std::regex_search(result, match, if_regex)) {
      std::string var_name = match[1].str();
      std::string content = match[2].str();
      if (variables.find(var_name) != variables.end() &&
          !variables[var_name].empty()) {
        result.replace(match.position(0), match.length(0), content);
      } else {
        result.replace(match.position(0), match.length(0), "");
      }
    }
    while (std::regex_search(result, match, unless_regex)) {
      std::string var_name = match[1].str();
      std::string content = match[2].str();
      if (variables.find(var_name) == variables.end() ||
          variables[var_name].empty())
        result.replace(match.position(0), match.length(0), content);
      else
        result.replace(match.position(0), match.length(0), "");
    }
  }
};

int main() {
  TemplateEngine engine;
  engine.set_variable("name", "Alice");
  engine.set_variable("age", "25");
  engine.set_variable("city", "New York");

  std::string basic_template =
      "Hello {{name}}! You are {{age}} years old and live in {{city}}.";
  std::cout << engine.render(basic_template) << std::endl;

  std::string conditional_template =
      "Welcome {{name}}! "
      "{{#if age}}You are {{age}} years old. {{/if}}"
      "{{#unless phone}}Please provide your phone number. {{/unless}}";

  std::cout << engine.render_with_conditionals(conditional_template)
            << std::endl;

  return 0;
}