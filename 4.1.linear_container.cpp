#include <algorithm>
#include <array>
#include <forward_list>
#include <iostream>
#include <list>
#include <vector>

int main() {
  //NOTE: Summary: array, vector, forward_list/list

  // how to reclaim the memory of the deleted elements in std::vector?
  std::vector<int> vec;
  for (auto i = 0; i < 5; ++i) {
    vec.push_back(i);
  }
  std::cout << "After inserting 5 elements to a vector:" << std::endl;
  std::cout << "Size: " << vec.size() << "; Capacity: " << vec.capacity() << std::endl;
  vec.shrink_to_fit();
  std::cout << "After `shrink_to_fit` call: " << std::endl;
  std::cout << "Size: " << vec.size() << "; Capacity: " << vec.capacity() << std::endl;

  // array: fixed size
  constexpr int x = 4;
  std::array<int, x> arr = {1, 2, 3, 4};
  std::sort(arr.begin(), arr.end(), [](int next, int prev) -> bool { return next >= prev; });
  std::cout << "Array size: ";
  std::cout << arr.size() << std::endl;
  // How to get the pointer to the first element of an array?
  // WARN: Cannot use C-stype array:
  // int *ptr = arr; // illegal

  // approach 1:
  int *ptr_1 = arr.data();
  // approach 2:
  int *ptr_2 = &arr[0];

  // singly-linked list
  // NOTE: the ONLY container in STL which has no size() method
  std::forward_list<int> sllist;
  sllist.push_front(1);
  sllist.pop_front();
  // can be iterated
  for (auto &&elem : sllist) {};

  // doubly-linked list
  std::list<int> dllist;
  dllist.push_front(1);
  dllist.push_back(2);
  dllist.size();
  for (auto &&elem : dllist) {};
  return 0;
}
