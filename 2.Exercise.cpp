#include <string>
#include <map>
#include <iostream>

template <typename Key, typename Value, typename F>
void update(std::map<Key, Value> &m, F foo) {
  // TODO: 2.1
  for (auto &&[key, value] : m) { value = foo(key); }
}

template <typename... Ts>
auto mean(Ts... args) {
  auto sum = (args + ...);
  return (double)sum / (double)sizeof...(args);
}

int main() {
  std::map<std::string, long long int> m {
    {"a", 1},
    {"b", 2},
    {"c", 3}
  };
  update(m, [](std::string key) { return std::hash<std::string>{}(key); });
  for (auto &&[key, value] : m)
    std::cout << key << ":" << value << std::endl;
  std::cout << "Mean: " << mean(1, 2, 3, 4) << std::endl;
}
