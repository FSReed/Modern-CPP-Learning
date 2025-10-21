#include <iostream>
#include <bitset>
#include <stdexcept>
#include <unordered_map>
#include <utility>
#include <vector>
#include <thread>
#include <chrono>
#include <future>

void testEmptyMap() {
  std::unordered_map<uint16_t, std::bitset<3>> record;
  record.insert(std::make_pair(12, std::bitset<3>(0xa)));
  std::cout << record[12] << std::endl;
  std::cout << record[10] << std::endl;
}

void testShiftBitset() {
  std::bitset<4> bset(0b1000);
  std::cout << (bset >> 2) << std::endl;
}

void testReinsert() {
  std::unordered_map<int, std::bitset<3>> record;
  record.insert(std::make_pair(0, 0xf));
  record.insert(std::make_pair(0, 0x1));
}

void testVector() {
  std::vector<bool> r1;
  std::vector<bool> r2(3, false);
  r1 = std::move(r2);
}

void do_work(int target,
             std::promise<int> number) {
  std::chrono::seconds duration(3);
  std::this_thread::sleep_for(duration);
  number.set_value(target);
}

void nonsense() {
  do {
    std::chrono::seconds duration(1);
    std::this_thread::sleep_for(duration);
    std::cout << "Nothing here" << std::endl;
  } while (true);
}

void testPromiseFuture() {
  std::promise<int> number;
  std::future<int> accept = number.get_future();
  std::thread worker(do_work, 10, std::move(number)); // Must use std::move here, because promise is not copyable
  std::thread another(nonsense);
  std::cout << accept.get() << std::endl;
  worker.join();
  another.join();
}

void testSharedPtr() {
  auto ptr1 = std::make_shared<int>(2);
  auto ptr2 = std::move(ptr1);
  std::cout << ptr1.use_count() << std::endl;
  std::cout << ptr2.use_count() << std::endl;
}

void testUniquePtr() {
  int a = 0;
  auto x = std::make_unique<int>(a);
  auto y = std::make_unique<int>(a);
  *x = *x + 1;
  std::cout << *y << std::endl;
}

void testUnorderedmap() {
  std::unordered_map<int, bool> mp;
  std::string result = mp[1] ? "True" : "False";
  std::cout << result << std::endl;
  std::cout << mp.count(1) << std::endl;
  std::cout << mp.size() << std::endl;
}

void testReference() {
  int array[4]{0, 1, 2, 3};
  int a = 100;
  int &b = a;
  array[0] = b;
  std::cout << "Before: " << array[0] << std::endl;
  a = 200;
  std::cout << "After: " << array[0] << std::endl;
  std::cout << "b: " << b << std::endl;
}

void testIterator() {
  std::vector<int> array = {1, 2, 3, 4};
  auto it = array.end() - 1;
  std::cout << *it << std::endl;
  ++it;
  std::cout << *it << std::endl;
  ++it;
  std::cout << *it << std::endl;
  ++it;
  std::cout << *it << std::endl;
  ++it;
  std::cout << *it << std::endl;
}

void testError() {
  auto err1 = [&]() {
    throw std::runtime_error("The first");
  };
  auto err2 = [&]() {
    try {
      err1();
    } catch (std::runtime_error &err) {
      std::cerr << err.what() << std::endl;
      throw std::runtime_error("The second");
    }
  };

  try {
    err2();
  } catch (std::runtime_error &err) {
    std::cerr << err.what() << std::endl;
  }
}

void testPushEmplace() {
  static int ts{0};
  class A {
   public:
    A() {
      ts_ = ts++;
      std::cout << "A(): " << ts_ << std::endl;
    }
    ~A() { std::cout << "~A(): " << ts_ << std::endl; }
    A(const A& other) {
      ts_ = ts++;
      std::cout << "A(const A& other): " << ts_ << " from " << other.ts_ << std::endl; }
    A(A&& other) noexcept {
      ts_ = ts++;
      std::cout << "A(A&& other): " << ts_ << " from " << other.ts_ << std::endl; }
   private:
    int ts_;
  };

  std::vector<A> vec;
  vec.reserve(4);
  A push_a;
  A emplace_a;
  std::cout << "Push:\n";
  vec.push_back(push_a);
  std::cout << "Emplace:\n";
  vec.emplace_back(emplace_a);
  std::cout << "End\n";

  std::cout << "Move Push:\n";
  vec.push_back(std::move(push_a));
  std::cout << "Move Emplace:\n";
  vec.emplace_back(std::move(emplace_a));
  std::cout << "End\n";
}

int main() {
  testPushEmplace();
  return 0;
}

