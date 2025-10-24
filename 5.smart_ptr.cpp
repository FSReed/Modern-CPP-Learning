#include <iostream>
#include <memory>

class A;
class B;

class A {
public:
  A() { std::cout << "A()" << std::endl; }
  ~A() { std::cout << "~A()" << std::endl; }
  std::shared_ptr<B> ptr_to_b_;
};
class B {
public:
  B() { std::cout << "B()" << std::endl; }
  ~B() { std::cout << "~B()" << std::endl; }
  std::shared_ptr<A> ptr_to_a_;
};

int main() {
  auto ptr = std::make_shared<int>(1);
  std::cout << "Create a shared ptr. Use count = " << ptr.use_count() << std::endl;
  std::weak_ptr<int> weak_ptr{ptr};
  std::cout << "Create a weak ptr. Now use count = " << ptr.use_count() << std::endl;
  auto origin = weak_ptr.lock();
  std::cout << "Use weak_ptr.lock() to get a shared ptr. ";
  std::cout << "ptr use_count() = " << ptr.use_count() << " ";
  std::cout << "new shared_ptr use count = " << origin.use_count() << std::endl;

  origin.reset();
  std::cout << "Reset the new ptr. ";
  std::cout << "ptr use_count() = " << ptr.use_count() << " ";
  std::cout << "new shared_ptr use count = " << origin.use_count() << std::endl;
  auto expired = weak_ptr.expired() ? "true" : "false";
  std::cout << "weak ptr expired?: " << expired << std::endl;

  ptr.reset();
  std::cout << "Reset the ptr. ";
  std::cout << "ptr use_count() = " << ptr.use_count() << " ";
  std::cout << "new shared_ptr use count = " << origin.use_count() << std::endl;
  expired = weak_ptr.expired() ? "true" : "false";
  std::cout << "weak ptr expired?: " << expired << std::endl;

  auto a = std::make_shared<A>();
  auto b = std::make_shared<B>();
  b->ptr_to_a_ = a;
  a->ptr_to_b_ = b;
  std::cout << "A ref B, and B ref A..." << std::endl;
  std::cout << "About to quit the program. See if the destructors are called..." << std::endl;
  return 0;
}
