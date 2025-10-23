#include <functional>
#include <iostream>

int foo(double i) {
  auto result = (int)i;
  std::cout << i << " to " << result << std::endl;
  return result;
};

auto GetFunc() -> std::function<int(double)> {
  return [](double i) -> int {
    auto result = (int)i;
    std::cout << i << " to " << result << std::endl;
    return result;
  };
};

void multi_foo(int a, int b, int c) {
  std::cout << a + b + c << std::endl;
};

auto get_bind() -> std::function<int(int, int)> {
  auto lambda = [](int a, int b, int c, int d) -> int {
    return a + b + c + d;
  };
  return std::bind(lambda, std::placeholders::_1, std::placeholders::_2, 3, 4);
};

int main() {
  // std::function is a wrapper,
  // whose instances can store, copy and call any target entity that can be called
  std::function<int(double)> func1 = foo;
  auto &&func2 = GetFunc();
  func1(0.2);
  func2(1.2);

  // std::bind and std::placeholders
  int x = 2;
  auto bind_func = std::bind(multi_foo, std::placeholders::_1, x, 3);
  bind_func(1); // should print 6

  // bind to a bind
  auto another_bind = get_bind();
  auto bind_then_bind = std::bind(another_bind, std::placeholders::_1, 2);
  std::cout << bind_then_bind(1) << std::endl;
  return 0;
}
