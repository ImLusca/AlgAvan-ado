#include <iostream>
#include <vector>
#include <algorithm>

int main()
{
  int nTestes;

  std::cin >> nTestes;

  while (nTestes--)
  {
    int nKids, maxWeight, nCabins = 0;
    std::vector<int> kidsWeight;

    std::cin >> nKids >> maxWeight;

    for (int i = 0; i < nKids; i++)
    {
      int kid;
      std::cin >> kid;
      kidsWeight.push_back(kid);
    }

    sort(kidsWeight.begin(), kidsWeight.end(), std::greater<int>());

    int pointerA = 0, pointerB = nKids - 1;

    while (pointerA <= pointerB)
    {
      nCabins++;
      if (pointerA == pointerB)
      {
        break;
      }

      if (kidsWeight[pointerA] + kidsWeight[pointerB] > maxWeight)
      {
        pointerA++;
        continue;
      }
      pointerA++;
      pointerB--;
    }

    std::cout << nCabins << std::endl;
  }

  return 0;
}
