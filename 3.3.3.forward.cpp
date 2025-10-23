#include <iostream>
#include <utility> // For std::forward and std::move
#include <vector>  // For std::vector as an expensive resource

// A class representing an expensive resource
class ExpensiveResource {
public:
  std::vector<int> data; // Simulate an expensive resource

  ExpensiveResource() : data(1000000, 0) { // Large vector for expense
    std::cout << "ExpensiveResource() - Default constructor" << std::endl;
  }

  // Copy constructor (expensive)
  ExpensiveResource(const ExpensiveResource &other) : data(other.data) {
    std::cout << "ExpensiveResource(const ExpensiveResource&) - Copy "
                 "constructor (expensive)"
              << std::endl;
  }

  // Move constructor (cheap)
  ExpensiveResource(ExpensiveResource &&other) noexcept
      : data(std::move(other.data)) {
    std::cout
        << "ExpensiveResource(ExpensiveResource&&) - Move constructor (cheap)"
        << std::endl;
  }

  // Copy assignment
  ExpensiveResource &operator=(const ExpensiveResource &other) {
    std::cout << "ExpensiveResource& operator=(const ExpensiveResource&) - "
                 "Copy assignment"
              << std::endl;
    if (this != &other) {
      data = other.data;
    }
    return *this;
  }

  // Move assignment
  ExpensiveResource &operator=(ExpensiveResource &&other) noexcept {
    std::cout
        << "ExpensiveResource& operator=(ExpensiveResource&&) - Move assignment"
        << std::endl;
    if (this != &other) {
      data = std::move(other.data);
    }
    return *this;
  }

  ~ExpensiveResource() {
    std::cout << "~ExpensiveResource() - Destructor" << std::endl;
  }
};

// Function that consumes an ExpensiveResource. It takes it by value,
// so it will either copy or move depending on the argument's value category.
void consumeResource(ExpensiveResource res) {
  std::cout << "  -> Inside consumeResource" << std::endl;
  // Do something with res
  std::cout << "  <- Exiting consumeResource" << std::endl;
}

// A wrapper function that takes an argument and passes it to consumeResource.
// Without std::forward, it might always copy.
template <typename T>
void processAndConsume(T &&arg) { // arg is a universal reference
  std::cout << "-> Inside processAndConsume" << std::endl;
  // Perform some processing here if needed
  // ...
  // Now pass the argument to consumeResource, preserving its original value
  // category
  consumeResource(std::forward<T>(arg));
  std::cout << "<- Exiting processAndConsume" << std::endl;
}

int main() {
  std::cout << "--- Case 1: Pass an Lvalue ---" << std::endl;
  ExpensiveResource myLvalueResource; // An lvalue object

  // When myLvalueResource (an lvalue) is passed:
  // 1. In processAndConsume, arg becomes ExpensiveResource&
  // 2. std::forward<ExpensiveResource&>(myLvalueResource) returns an lvalue
  // reference.
  // 3. consumeResource(lvalue_reference) calls ExpensiveResource's copy
  // constructor.
  processAndConsume(myLvalueResource); // Should trigger a copy
  std::cout << "-------------------------------" << std::endl << std::endl;

  std::cout << "--- Case 2: Pass an Rvalue (temporary object) ---" << std::endl;
  // When ExpensiveResource{} (an rvalue) is passed:
  // 1. In processAndConsume, arg becomes ExpensiveResource&& (a named rvalue
  // reference, itself an lvalue)
  // 2. std::forward<ExpensiveResource&&>(arg) returns an rvalue reference.
  // 3. consumeResource(rvalue_reference) calls ExpensiveResource's move
  // constructor.
  processAndConsume(ExpensiveResource{}); // Should trigger a move
  std::cout << "-------------------------------" << std::endl << std::endl;

  std::cout << "--- Case 3: Pass an Rvalue (std::move an lvalue) ---"
            << std::endl;
  ExpensiveResource anotherLvalueResource;
  // When std::move(anotherLvalueResource) (an rvalue) is passed:
  // 1. In processAndConsume, arg becomes ExpensiveResource&&
  // 2. std::forward<ExpensiveResource&&>(arg) returns an rvalue reference.
  // 3. consumeResource(rvalue_reference) calls ExpensiveResource's move
  // constructor.
  processAndConsume(std::move(anotherLvalueResource)); // Should trigger a move
  std::cout << "-------------------------------" << std::endl << std::endl;

  return 0;
}
