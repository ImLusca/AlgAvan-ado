#include <iostream>
#include <vector>

void visitaCidades(int cidadeInicial, const std::vector<std::vector<int>>& voos,
                   std::vector<bool>& visitadas)
{
  std::vector<int> pilha;
  pilha.push_back(cidadeInicial);
  visitadas[cidadeInicial] = true;

  while (!pilha.empty())
  {
    int cidadeAtual = pilha.back();
    pilha.pop_back();

    for (int proximaCidade : voos[cidadeAtual])
    {
      if (visitadas[proximaCidade])
      {
        continue;
      }

      visitadas[proximaCidade] = true;
      pilha.push_back(proximaCidade);
    }
  }
}

int main()
{
  int nCidades, nVoos;
  std::cin >> nCidades >> nVoos;

  std::vector<std::vector<int>> voos(nCidades + 1);
  std::vector<std::vector<int>> voosInvertidos(nCidades + 1);

  for (int i = 0; i < nVoos; i++)
  {
    int origem, destino;
    std::cin >> origem >> destino;

    voos[origem].push_back(destino);
    voosInvertidos[destino].push_back(origem);
  }

  std::vector<bool> cidadesAlcancadas(nCidades + 1, false);
  visitaCidades(1, voos, cidadesAlcancadas);

  for (int i = 1; i <= nCidades; i++)
  {
    if (!cidadesAlcancadas[i])
    {
      std::cout << "NAO" << std::endl;
      return 0;
    }
  }

  std::vector<bool> cidadesQueChegamEmUm(nCidades + 1, false);
  visitaCidades(1, voosInvertidos, cidadesQueChegamEmUm);

  for (int i = 1; i <= nCidades; i++)
  {
    if (!cidadesQueChegamEmUm[i])
    {
      std::cout << "NAO" << std::endl;
      return 0;
    }
  }

  std::cout << "SIM" << std::endl;

  return 0;
}
