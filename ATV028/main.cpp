#include <algorithm>
#include <iostream>
#include <limits>

struct Retangulo {
  long long minX;
  long long maxX;
  long long minY;
  long long maxY;
};

Retangulo leRetangulo() {
  Retangulo retangulo;
  retangulo.minX = std::numeric_limits<long long>::max();
  retangulo.maxX = std::numeric_limits<long long>::min();
  retangulo.minY = std::numeric_limits<long long>::max();
  retangulo.maxY = std::numeric_limits<long long>::min();

  for (int i = 0; i < 4; i++) {
    long long x, y;
    std::cin >> x >> y;

    retangulo.minX = std::min(retangulo.minX, x);
    retangulo.maxX = std::max(retangulo.maxX, x);
    retangulo.minY = std::min(retangulo.minY, y);
    retangulo.maxY = std::max(retangulo.maxY, y);
  }

  return retangulo;
}

bool existeColisao(const Retangulo& primeiro, const Retangulo& segundo) {
  bool colideNoEixoX =
      std::max(primeiro.minX, segundo.minX) <=
      std::min(primeiro.maxX, segundo.maxX);
  bool colideNoEixoY =
      std::max(primeiro.minY, segundo.minY) <=
      std::min(primeiro.maxY, segundo.maxY);

  return colideNoEixoX && colideNoEixoY;
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Retangulo primeiroRetangulo = leRetangulo();
  Retangulo segundoRetangulo = leRetangulo();

  if (existeColisao(primeiroRetangulo, segundoRetangulo)) {
    std::cout << "SIM" << std::endl;
  } else {
    std::cout << "NAO" << std::endl;
  }

  return 0;
}
