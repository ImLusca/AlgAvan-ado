#include <iostream>
#include <vector>

int main() {
  int nBaloes;
  std::vector<int> baloes;

  std::cin >> nBaloes;

  baloes.push_back(1);

  for (int i = 0; i < nBaloes; i++) {
    int balao;
    std::cin >> balao;
    baloes.push_back(balao);
  }

  baloes.push_back(1);

  std::vector<std::vector<int>> maxPontos(nBaloes + 2,
                                          std::vector<int>(nBaloes + 2, 0));

  for (int tamanhoIntervalo = 1; tamanhoIntervalo <= nBaloes;
       tamanhoIntervalo++) {
    for (int esquerda = 1; esquerda + tamanhoIntervalo - 1 <= nBaloes;
         esquerda++) {
      int direita = esquerda + tamanhoIntervalo - 1;

      for (int ultimoBalao = esquerda; ultimoBalao <= direita; ultimoBalao++) {
        int pontosAtual =
            maxPontos[esquerda][ultimoBalao - 1] +
            maxPontos[ultimoBalao + 1][direita] +
            baloes[esquerda - 1] * baloes[ultimoBalao] * baloes[direita + 1];

        if (pontosAtual > maxPontos[esquerda][direita]) {
          maxPontos[esquerda][direita] = pontosAtual;
        }
      }
    }
  }

  std::cout << maxPontos[1][nBaloes] << std::endl;

  return 0;
}
