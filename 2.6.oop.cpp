#include <iostream>

class Base {
public:
  Base() {
    std::cout << "Base()" << std::endl;
    v1_ = 1;
  }
  // Delegate constructor:
  Base(double d) : Base() {
    std::cout << "Base(double)" << std::endl;
    v2_ = d;
  }
  // override
  virtual void f(int) = 0;
  // final
  virtual void g(int) final {};
private:
  int v1_;
  double v2_;
};

class DerivedBase final : public Base {
public:
  // Inheritance constructor
  using Base::Base;
  virtual void f(int) override {};
  // virtual void f(double) override; // illegal

  // virtual void g(int);  // illegal
};

// illegal. DerivedBase has final
// class AnotherDerivedBase : public DerivedBase {};

// Strongly typed enumeration
enum class Enum : long long {
  value1,
  value2,
  value3 = 100,
  value4 = 100
};


int main() {
  DerivedBase db_1;
  DerivedBase db_2{3.14};

  if (Enum::value3 == Enum::value4) {
    std::cout << "Comparable inside the enumeration" << std::endl;
  }

  // Compiler: Invalid operands to binary expression ('Enum' and 'int') [typecheck_invalid_operands]
  // Enum::value3 == 100;  // illegal
  return 0;
}
