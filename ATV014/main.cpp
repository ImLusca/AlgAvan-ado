#include <iostream>
#include <limits>
#include <vector>

int main() {
  int nLinhas, nColunas;
  std::cin >> nLinhas >> nColunas;

  std::vector<std::vector<int>> fazenda(nLinhas, std::vector<int>(nColunas));

  for (int i = 0; i < nLinhas; i++) {
    for (int j = 0; j < nColunas; j++) {
      std::cin >> fazenda[i][j];
    }
  }

  const long long caminhoImpossivel =
      std::numeric_limits<long long>::lowest() / 4;
  std::vector<long long> melhorLinhaAnterior(nColunas, caminhoImpossivel);

  if (fazenda[0][0] == -1) {
    std::cout << -1 << std::endl;
    return 0;
  }

  melhorLinhaAnterior[0] = fazenda[0][0];

  for (int j = 1; j < nColunas; j++) {
    if (fazenda[0][j] == -1 ||
        melhorLinhaAnterior[j - 1] == caminhoImpossivel) {
      melhorLinhaAnterior[j] = caminhoImpossivel;
      continue;
    }

    melhorLinhaAnterior[j] = melhorLinhaAnterior[j - 1] + fazenda[0][j];
  }

  for (int i = 1; i < nLinhas; i++) {
    std::vector<long long> esquerdaParaDireita(nColunas, caminhoImpossivel);
    std::vector<long long> direitaParaEsquerda(nColunas, caminhoImpossivel);
    std::vector<long long> melhorLinhaAtual(nColunas, caminhoImpossivel);

    if (fazenda[i][0] != -1 && melhorLinhaAnterior[0] != caminhoImpossivel) {
      esquerdaParaDireita[0] = melhorLinhaAnterior[0] + fazenda[i][0];
    }

    for (int j = 1; j < nColunas; j++) {
      if (fazenda[i][j] == -1) {
        continue;
      }

      long long melhorCaminho = melhorLinhaAnterior[j];

      if (esquerdaParaDireita[j - 1] > melhorCaminho) {
        melhorCaminho = esquerdaParaDireita[j - 1];
      }

      if (melhorCaminho != caminhoImpossivel) {
        esquerdaParaDireita[j] = melhorCaminho + fazenda[i][j];
      }
    }

    if (fazenda[i][nColunas - 1] != -1 &&
        melhorLinhaAnterior[nColunas - 1] != caminhoImpossivel) {
      direitaParaEsquerda[nColunas - 1] =
          melhorLinhaAnterior[nColunas - 1] + fazenda[i][nColunas - 1];
    }

    for (int j = nColunas - 2; j >= 0; j--) {
      if (fazenda[i][j] == -1) {
        continue;
      }

      long long melhorCaminho = melhorLinhaAnterior[j];

      if (direitaParaEsquerda[j + 1] > melhorCaminho) {
        melhorCaminho = direitaParaEsquerda[j + 1];
      }

      if (melhorCaminho != caminhoImpossivel) {
        direitaParaEsquerda[j] = melhorCaminho + fazenda[i][j];
      }
    }

    for (int j = 0; j < nColunas; j++) {
      if (esquerdaParaDireita[j] > direitaParaEsquerda[j]) {
        melhorLinhaAtual[j] = esquerdaParaDireita[j];
        continue;
      }

      melhorLinhaAtual[j] = direitaParaEsquerda[j];
    }

    melhorLinhaAnterior = melhorLinhaAtual;
  }

  if (melhorLinhaAnterior[nColunas - 1] == caminhoImpossivel) {
    std::cout << -1 << std::endl;
    return 0;
  }

  std::cout << melhorLinhaAnterior[nColunas - 1] << std::endl;

  return 0;
}
