#include <iostream>

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  long long n;
  std::cin >> n;

  if (n % 2 == 0) {
    std::cout << "Primeiro" << std::endl;
  } else {
    std::cout << "Segundo" << std::endl;
  }

  return 0;
}
