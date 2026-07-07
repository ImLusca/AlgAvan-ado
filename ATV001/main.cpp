#include <iostream>
#include <unordered_map>

int main()
{

  int numTestes;
  std::cin >> numTestes;

  for (int i = 0; i < numTestes; i++)
  {
    std::cout << "Case " << i + 1 << ": ";
    int nTemas;
    std::unordered_map<std::string, int> nDiasTema;
    std::cin >> nTemas;

    while (nTemas--)
    {
      std::string tema;
      int nDias;
      std::cin >> tema >> nDias;
      nDiasTema.insert({tema, nDias});
    }

    int limitePrazo;
    std::cin >> limitePrazo;

    std::string assunto;
    std::cin >> assunto;

    if (nDiasTema.find(assunto) == nDiasTema.end())
    {
      std::cout << "Do your own homework!\n";
      continue;
    }

    int nDiasResolver = nDiasTema[assunto];

    if (nDiasResolver <= limitePrazo)
    {
      std::cout << "Yessss\n";
      continue;
    }
    if (nDiasResolver <= limitePrazo + 5)
    {
      std::cout << "Late\n";
      continue;
    }
    std::cout << "Do your own homework!\n";
  }

  return 0;
}