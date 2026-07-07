#include <iostream>

int main() {
  long long n;
  std::cin >> n;

  if (n % 4 == 0) {
    std::cout << "Segundo" << std::endl;
  } else {
    std::cout << "Primeiro" << std::endl;
  }

  return 0;
}
