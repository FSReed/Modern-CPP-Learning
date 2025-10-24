#include <iostream>
#include <regex>

int main() {
  std::string pattern("[a-zA-Z]+\\.txt");
  // Alternative:
  // std::string pattern(R"([a-zA-Z]\.txt)");

  std::string names[] = {"F.txt", "S.mp4", "Reed.cpp", "a0.txt"};
  std::regex reg(pattern);
  for (const auto &str : names) {
    std::cout << str << ": " << std::regex_match(str, reg) << std::endl;
  }

  // match result
  std::cout << "Group match:" << std::endl;
  std::regex group_reg("([A-Z]+)\\.txt");
  std::smatch group_match;
  for (const auto &str : names) {
    if (std::regex_match(str, group_match, group_reg)) {
      // the first element of std::smatch matches the entire string
      // the second element of std::smatch matches the first expression
      // with brackets
      if (group_match.size() == 2) {
        std::cout << str << " match[0]: " << group_match[0].str() << std::endl;
        std::cout << str << " match[1]: " << group_match[1].str() << std::endl;
      }
    }
  }
  return 0;
}
