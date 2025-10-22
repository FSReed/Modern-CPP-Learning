#include <iostream>

void Example() {
  int a = 1;
  int b = 2;
  static_assert(std::is_same<decltype(a + b), int>::value, "");
  std::cout << "static check passed" << std::endl;
}

// Use trailing return type
template <typename T, typename U>
auto ReturnAnother(T t, U u) -> decltype(t + u) {
  return t + u;
};
// From C++14, we can use auto in this case
// NOTE: C++14
template <typename T, typename U>
auto Cpp17ReturnAnother(T t, U u)  {
  return t + u;
};

int main() {
  Example();
  auto w = Cpp17ReturnAnother<int, double>(1, 2);
  if (std::is_same<decltype(w), double>::value) {
      std::cout << "w is double" << std::endl;
  }
}
