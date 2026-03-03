#include "BiList.hpp"
#include <iostream>

int main()
{
  int a[] = { 10, 20, 30, 40 };
  size_t n = std::size(a);

  BiList<int>* f = from_array(a, n);

  traverse<int>([](int x)
  {
    std::cout << x << " ";
  }, f);
  std::cout << "\n";

  clear(f);
  delete f;
  return 0;
}