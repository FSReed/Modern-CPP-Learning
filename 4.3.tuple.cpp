#include <iostream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <variant>

// NOTE: C++17: Runtime Indexing using std::variant
template <size_t n, typename... T>
auto _tuple_index(const std::tuple<T...> &tpl, size_t i) -> std::variant<T...> {
  if constexpr (n >= sizeof...(T)) {
    throw std::out_of_range("Out of range");
  } else {
    if (i == n)
      return std::variant<T...>{std::in_place_index<n>, std::get<n>(tpl)};
    return _tuple_index<n + 1>(tpl, i);
  }
}
template <typename... T>
auto tuple_index(const std::tuple<T...> &tpl, size_t i) -> std::variant<T...> {
  return _tuple_index<0>(tpl, i);
}

// Get the tuple size. Usage: std::tuple_size<T>::value
// So we can pass the tuple to a template function, then get the tuple size using the type template parameter
template <typename TPL>
auto tuple_len(TPL &tpl) {
  return std::tuple_size<TPL>::value;
}

template <typename T0, typename ... Ts>
std::ostream & operator<< (std::ostream & s, std::variant<T0, Ts...> const & v) { 
    std::visit([&](auto && x){ s << x;}, v);
    return s;
}

int main() {
  auto t = std::make_tuple<int, double, double, std::string>(1, 2.2, 3.3, "Hello");
  // Get elements from the tuple, using index
  std::cout << "Use index 0: ";
  std::cout << std::get<0>(t) << std::endl;
  // NOTE: C++14: use types to get elements
  std::cout << "Use type std::string: ";
  std::cout << std::get<std::string>(t) << std::endl;
  // auto d = std::get<double>(t);  // illegal

  // bind to elements using std::tie
  int a;
  double b, c;
  std::string d;
  std::tie(a, b, c, d) = t;

  // NOTE: C++17: structured bind
  auto [a1, b1, c1, d1] = t;

  // Runtime indexing
  int idx = 2;
  std::cout << "Runtime index 2: ";
  std::cout << tuple_index(t, idx) << std::endl;

  // merge tuples
  std::tuple<int, int> another_tuple{14, 15};
  auto new_tuple = std::tuple_cat(another_tuple, t);

  // tuple iteration
  auto len = tuple_len(new_tuple);
  std::cout << "Iterate the new tuple:" << std::endl;
  for (auto i = 0; i < len; ++i) {
    std::cout << tuple_index(new_tuple, i) << std::endl;
  }

  return 0;
}
