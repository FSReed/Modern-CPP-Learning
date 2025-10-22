#define LEN_1 10

int len_2() {
  int i = 2;
  return i;
}

constexpr int len_3() { return 5; }

// Can be compiled in C++11
constexpr int fibonacci(int i) {
  return i == 1 || i == 2 ? 1 : fibonacci(i - 1) + fibonacci(i - 2);
}

// Can be compiled in C++14: local variables, loop, branch
constexpr int fib(int i) {
  /* Using C++11:
   * warning: use of this statement in a constexpr function is a C++14 extension
   * [-Wc++14-extensions] */
  if (i == 1) {
    return 1;
  }
  if (i == 2) {
    return 2;
  }
  return fib(i - 1) + fib(i - 2);
}

int main() {
  int arr_1[LEN_1];
  int arr_3[len_3()];
  int arr_4[fibonacci(4)];

  // WARN: These definitions are ILLEGAL, but they will become legal under the
  // compiler's optimization
  int arr_2[len_2()];
  int len = 10;
  int wrong_arr[len]; // illegal
  const int len_const = len + 10;
  int wrong_arr_const[len_const]; // illegal. It's a constant, not a constant
                                  // expression
  return 0;
}
