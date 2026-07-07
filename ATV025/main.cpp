#include <math.h>

#include <iostream>

int main() {
  u_long target;

  std::cin >> target;

  u_long A = floor(target / 3);
  u_long B = floor(target / 5);
  u_long C = floor(target / 15);

  std::cout << A << " " << B << " " << C;

  return 0;
}