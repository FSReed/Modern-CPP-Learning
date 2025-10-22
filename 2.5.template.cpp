#include <iostream>
#include <vector>

template <typename T, typename U>
class MagicType {
 public:
  T dark;
  U magic;
};

// Type alias template
using DarkMagic = MagicType<int, double>;
template <typename T>
using TrueMagic = MagicType<std::vector<T>, std::vector<int>>;

// Variadic templates (可变参数模板)
template <typename... Ts>
class Magic;

/* How to resolve the arguments? */

// 1. recursive template function (递归模板函数)
template <typename T>
void printf11(T t) {
  std::cout << t << std::endl;
}
template <typename T, typename... Ts>
void printf11(T t, Ts... args) {
  std::cout << t << " ";
  printf11(args...);
}
// 2. 变参模板展开
// NOTE: C++17
template <typename T, typename... Ts>
void printf17(T t, Ts... args) {
  std::cout << t << " ";
  if constexpr (sizeof...(args) > 0) {
    printf17(args...);
  } else {
    std::cout << std::endl;
  }
}

// fold expression
// NOTE: C++17
template <typename... T>
auto sum(T... args) {
  return (args + ...);
}
template <typename... T>
auto mul(T... args) {
  return (args * ...);
}

int main() {
  auto dark_magic = DarkMagic();
  auto true_magic = TrueMagic<double>();
  printf11(11, "From C++11");
  printf17(17, "From C++17");
  std::cout << "Sum 1 to 10 = " << sum(1, 2, 3, 4, 5, 6, 7, 8, 9, 10) << std::endl;
  std::cout << "Mul: " << mul(2, 3, 1.4) << std::endl;
}
