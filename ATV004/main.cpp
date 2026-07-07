#include <iostream>
#include <vector>
#include <algorithm>

int main()
{

  int minHeight, nRegas = 0;
  std::vector<short> monthHeights;

  std::cin >> minHeight;

  for (int i = 0; i < 12; i++)
  {
    short h;
    std::cin >> h;
    monthHeights.push_back(h);
  }

  std::sort(monthHeights.begin(), monthHeights.end(), std::greater<int>());

  for (short h : monthHeights)
  {
    if (minHeight <= 0)
      break;
    nRegas++;
    minHeight -= h;
  }

  if (minHeight > 0)
  {
    std::cout << "nao cresce" << std::endl;
    return 0;
  }

  std::cout << nRegas << std::endl;

  return 0;
}