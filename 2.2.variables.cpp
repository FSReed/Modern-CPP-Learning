#include <initializer_list>
#include <iostream>
#include <vector>
#include <tuple>

// Initializer list
class Foo {
 public:
  std::vector<int> array_;
  Foo(std::initializer_list<int> list) {
    for (auto &element : list) {
      array_.push_back(element);
    }
  }
};

auto f() -> std::tuple<int, double, int> {
  return std::make_tuple(1, 2.2, 3);
}

class BeforeCpp11 {
 public:
  int a_;
  int b_;
  int c_;
  BeforeCpp11(int a, int b, int c) : a_(a), b_(b), c_(c) {}
};

int main() {
  Foo foo = {1, 2, 3, 4, 5};
  BeforeCpp11 bef = {1, 2, 3};

  // structured bind
  // NOTE: C++17
  auto [i1, d1, i2] = f();
  std::cout << i1 << " " << d1 << " " << i2 << std::endl;
}
