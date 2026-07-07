#include <algorithm>
#include <iostream>

struct Ponto {
  long long x;
  long long y;
};

long long calculaProdutoVetorial(const Ponto& a, const Ponto& b,
                                 const Ponto& c) {
  long long abX = b.x - a.x;
  long long abY = b.y - a.y;
  long long acX = c.x - a.x;
  long long acY = c.y - a.y;

  return abX * acY - abY * acX;
}

bool estaDentroDoIntervalo(long long valor, long long limiteA,
                           long long limiteB) {
  return std::min(limiteA, limiteB) <= valor &&
         valor <= std::max(limiteA, limiteB);
}

bool estaNoSegmento(const Ponto& inicio, const Ponto& fim, const Ponto& ponto) {
  return calculaProdutoVetorial(inicio, fim, ponto) == 0 &&
         estaDentroDoIntervalo(ponto.x, inicio.x, fim.x) &&
         estaDentroDoIntervalo(ponto.y, inicio.y, fim.y);
}

bool possuemSinaisOpostos(long long primeiro, long long segundo) {
  return (primeiro < 0 && segundo > 0) || (primeiro > 0 && segundo < 0);
}

bool existeIntersecao(const Ponto& a, const Ponto& b, const Ponto& c,
                      const Ponto& d) {
  long long orientacaoC = calculaProdutoVetorial(a, b, c);
  long long orientacaoD = calculaProdutoVetorial(a, b, d);
  long long orientacaoA = calculaProdutoVetorial(c, d, a);
  long long orientacaoB = calculaProdutoVetorial(c, d, b);

  if (estaNoSegmento(a, b, c) || estaNoSegmento(a, b, d) ||
      estaNoSegmento(c, d, a) || estaNoSegmento(c, d, b)) {
    return true;
  }

  return possuemSinaisOpostos(orientacaoC, orientacaoD) &&
         possuemSinaisOpostos(orientacaoA, orientacaoB);
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Ponto a, b, c, d;
  std::cin >> a.x >> a.y >> b.x >> b.y;
  std::cin >> c.x >> c.y >> d.x >> d.y;

  if (existeIntersecao(a, b, c, d)) {
    std::cout << "SIM" << std::endl;
  } else {
    std::cout << "NAO" << std::endl;
  }

  return 0;
}
