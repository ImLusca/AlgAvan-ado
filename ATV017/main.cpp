#include <iostream>
#include <vector>

int main()
{
  int nConvidados, nBlusas;
  std::cin >> nConvidados >> nBlusas;

  const int modulo = 1000000007;
  std::vector<std::vector<int>> donosBlusas(nBlusas + 1);

  for (int i = 0; i < nConvidados; i++)
  {
    int nBlusasPessoa;
    std::cin >> nBlusasPessoa;

    for (int j = 0; j < nBlusasPessoa; j++)
    {
      int blusa;
      std::cin >> blusa;
      donosBlusas[blusa].push_back(i);
    }
  }

  std::vector<int> combinacoes(1 << nConvidados, 0);
  combinacoes[0] = 1;

  for (int blusa = 1; blusa <= nBlusas; blusa++)
  {
    std::vector<int> novasCombinacoes = combinacoes;

    for (int mascara = 0; mascara < (1 << nConvidados); mascara++)
    {
      if (combinacoes[mascara] == 0)
      {
        continue;
      }

      for (int pessoa : donosBlusas[blusa])
      {
        if (mascara & (1 << pessoa))
        {
          continue;
        }

        int novaMascara = mascara | (1 << pessoa);
        novasCombinacoes[novaMascara] =
            (novasCombinacoes[novaMascara] + combinacoes[mascara]) % modulo;
      }
    }

    combinacoes = novasCombinacoes;
  }

  std::cout << combinacoes[(1 << nConvidados) - 1] << std::endl;

  return 0;
}
