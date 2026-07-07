#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

struct Intervalo {
  long double inicio;
  long double fim;
};

Intervalo calculaIntervaloCoberto(long double posicao, long double raio,
                                  long double largura) {
  long double meiaLargura = largura / 2.0L;
  long double alcanceHorizontal =
      std::sqrt(raio * raio - meiaLargura * meiaLargura);

  return {posicao - alcanceHorizontal, posicao + alcanceHorizontal};
}

int calculaMenorQuantidade(std::vector<Intervalo>& intervalos,
                           long double comprimento) {
  std::sort(intervalos.begin(), intervalos.end(),
            [](const Intervalo& a, const Intervalo& b) {
              if (a.inicio != b.inicio) return a.inicio < b.inicio;
              return a.fim > b.fim;
            });

  const long double EPS = 1e-12L;
  long double coberturaAtual = 0.0L;
  int quantidade = 0;
  size_t indice = 0;

  while (coberturaAtual < comprimento - EPS) {
    long double melhorCobertura = coberturaAtual;

    while (indice < intervalos.size() &&
           intervalos[indice].inicio <= coberturaAtual + EPS) {
      melhorCobertura = std::max(melhorCobertura, intervalos[indice].fim);
      indice++;
    }

    if (melhorCobertura <= coberturaAtual + EPS) {
      return -1;
    }

    coberturaAtual = melhorCobertura;
    quantidade++;
  }

  return quantidade;
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int nSprinklers;
  long double comprimento, largura;
  if (!(std::cin >> nSprinklers >> comprimento >> largura)) {
    return 0;
  }

  std::vector<Intervalo> intervalos;

  for (int i = 0; i < nSprinklers; i++) {
    long double posicao, raio;
    std::cin >> posicao >> raio;

    if (2.0L * raio <= largura) {
      continue;
    }

    intervalos.push_back(calculaIntervaloCoberto(posicao, raio, largura));
  }

  std::cout << calculaMenorQuantidade(intervalos, comprimento) << std::endl;

  return 0;
}
