#include <iostream>
#include <vector>

int main()
{
  int nPosicoes;
  std::vector<int> maxSaltos;

  std::cin >> nPosicoes;

  for (int i = 0; i < nPosicoes; i++)
  {
    int salto;
    std::cin >> salto;
    maxSaltos.push_back(salto);
  }

  int nPassos = 0, fimAtual = 0, posicaoMaisDistante = 0;

  for (int i = 0; i < nPosicoes - 1; i++)
  {
    if (i > posicaoMaisDistante)
    {
      std::cout << "Salto impossivel" << std::endl;
      return 0;
    }

    if (i + maxSaltos[i] > posicaoMaisDistante)
    {
      posicaoMaisDistante = i + maxSaltos[i];
    }

    if (i == fimAtual)
    {
      nPassos++;
      fimAtual = posicaoMaisDistante;
    }
  }

  if (posicaoMaisDistante < nPosicoes - 1)
  {
    std::cout << "Salto impossivel" << std::endl;
    return 0;
  }

  std::cout << nPassos << std::endl;

  return 0;
}
