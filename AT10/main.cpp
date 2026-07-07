#include <iostream>
#include <vector>

int main()
{
  int nLivros, orcamentoMax;
  std::vector<int> precoLivros, nPaginasLivros;

  std::cin >> nLivros >> orcamentoMax;

  for (int i = 0; i < nLivros; i++)
  {
    int preco;
    std::cin >> preco;
    precoLivros.push_back(preco);
  }

  for (int i = 0; i < nLivros; i++)
  {
    int nPaginas;
    std::cin >> nPaginas;
    nPaginasLivros.push_back(nPaginas);
  }

  std::vector<int> maxPaginas(orcamentoMax + 1, 0);

  for (int i = 0; i < nLivros; i++)
  {
    for (int j = orcamentoMax; j >= precoLivros[i]; j--)
    {
      if (maxPaginas[j - precoLivros[i]] + nPaginasLivros[i] > maxPaginas[j])
      {
        maxPaginas[j] = maxPaginas[j - precoLivros[i]] + nPaginasLivros[i];
      }
    }
  }

  std::cout << maxPaginas[orcamentoMax] << std::endl;

  return 0;
}
