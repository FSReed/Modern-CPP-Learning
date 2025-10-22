#include <iostream>
#include <memory>

int main() {
  auto empty_lambda = []() {
    std::cout << "Empty lambda here~" << std::endl;
  };
  empty_lambda();

  int v1 = 0, v2 = 0;
  auto capture_lambda = [v1, &v2]() {
    v2 = 4;
  };
  std::cout << "Before: " << std::endl;
  std::cout << v1 << " " << v2 << std::endl;
  capture_lambda();
  std::cout << "After: " << std::endl;
  std::cout << v1 << " " << v2 << std::endl;

  // How to capture expressions?
  // NOTE: C++14:
  // Allow the captured members to be initialized with arbitrary expressions
  auto important = std::make_unique<int>(1);
  auto expr_capture = [ptr = std::move(important)](int x, int y) {
    return x + y + *ptr;
  };
  std::cout << "Expression capture: " << expr_capture(3, 3) << std::endl;

  // NOTE: C++14: Generic Lambda
  auto generic_lambda = [](auto x, auto y) {
  std::cout << x + y << std::endl;
  };
  generic_lambda(1, 2);
  generic_lambda(1.2, 3.4);

  return 0;
}
