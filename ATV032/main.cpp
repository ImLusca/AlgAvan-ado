#include <iostream>

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int quantidadePilhas;
  std::cin >> quantidadePilhas;

  long long xorTotal = 0;
  for (int i = 0; i < quantidadePilhas; i++) {
    long long pedras;
    std::cin >> pedras;
    xorTotal ^= pedras;
  }

  if (xorTotal == 0) {
    std::cout << "Segundo" << std::endl;
  } else {
    std::cout << "Primeiro" << std::endl;
  }

  return 0;
}
