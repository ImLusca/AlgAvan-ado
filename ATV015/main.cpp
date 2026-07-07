#include <iostream>
#include <string>

int main() {
  int nTestes;
  std::cin >> nTestes;

  while (nTestes--) {
    int nLinhas, nColunas;
    std::cin >> nLinhas >> nColunas;

    int menorLinha = nLinhas;
    int menorColuna = nColunas;
    int maiorColuna = -1;

    for (int i = 0; i < nLinhas; i++) {
      std::string linha;
      std::cin >> linha;

      for (int j = 0; j < nColunas; j++) {
        if (linha[j] != 'B') continue;

        if (i < menorLinha) menorLinha = i;
        if (j < menorColuna) menorColuna = j;
        if (j > maiorColuna) maiorColuna = j;
      }
    }

    if (maiorColuna == -1) {
      std::cout << "0 0" << std::endl;
      continue;
    }

    int alturaRetangulo = nLinhas - menorLinha;
    int larguraRetangulo = maiorColuna - menorColuna + 1;

    std::cout << alturaRetangulo << " " << larguraRetangulo << std::endl;
  }

  return 0;
}
