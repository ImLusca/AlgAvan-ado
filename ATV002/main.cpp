#include <iostream>

int main()
{
  int nTestes, nXMoedas, nYMoedas;

  std::cin >> nTestes;

  while (nTestes--)
  {
    std::cin >> nXMoedas >> nYMoedas;

    if (nXMoedas % 2 || (nXMoedas == 0 && nYMoedas % 2))
    {
      std::cout << "NO" << std::endl;
      continue;
    }

    std::cout << "YES" << std::endl;
  }

  return 0;
}