#include <iostream>
#include <utility>
#include <vector>

class A {
 public:
  A() {
    std::cout << "A()" << std::endl;
  }
  ~A() {
    std::cout << "~A()" << std::endl;
  }
  A(const A& other) {
    std::cout << "A(const A& other)" << std::endl;
  }
  A(A&& other) {
    std::cout << "A(A&& other)" << std::endl;
  }
};

template <typename T>
void reference(T& val) {
  std::cout << "Lvalue" << std::endl;
  std::cout << "------" << std::endl;
}

template <typename T>
void reference(T&& val) {
  std::cout << "Rvalue" << std::endl;
  std::cout << "------" << std::endl;
}

template <typename T>
void pass(T&& v) {
  reference(std::forward<T>(v));
}

void string_is_lvalue() {
  static_assert(std::is_same<decltype("01234"), const char (&)[6]>::value, "");
  std::cout << "string literal is an lvalue" << std::endl;
  const char (&left)[6]= "01234";
  // Reference to type 'const char[6]' could not bind to an lvalue of type 'const char[6]'
  // const char (&&right)[6]= "01234";
  std::cout << "Reference string: " << std::endl;
  reference(left);
}

int main() {
  // NOTE: string literal is an lvalue
  string_is_lvalue();

  A a1, a2;
  std::cout << "Begin: " << std::endl;
  // NOTE: pvalue
  std::cout << "Reference pvalue 1:" << std::endl;
  reference(1);  // pvalue
  // NOTE: xvalue
  std::cout << "Reference xvalue std::vector:" << std::endl;
  reference(std::vector<int>(1, 1));
  std::cout << "Reference A:" << std::endl;
  reference(a1);
  // NOTE: rvalue reference
  // std::move will unconditionally convert lvalue parameters to rvalues.
  std::cout << "Reference std::move(A):" << std::endl;
  reference(std::move(a1));

  // WARN: rvalue reference is an lvalue!
  int &&a = 1;
  std::cout << "Reference an rvalue reference:" << std::endl;
  reference(a);

  // NOTE: Perfect forwarding
  std::cout << "Forward xvalue A():" << std::endl;
  pass(A{});
  std::cout << "Forward A&:" << std::endl;
  pass(a2);
  std::cout << "Forward A&&:" << std::endl;
  pass(std::move(a2));
  std::cout << "Forward xvalue std::vector:" << std::endl;
  pass(std::vector<int>(1, 1));

  return 0;
}
