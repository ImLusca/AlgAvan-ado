#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>

int findMinSteps(int targetValue, const std::vector<int>& values) {
  std::vector<int> memo(targetValue + 1, targetValue + 1);

  memo[0] = 0;

  for (int i = 0; i < targetValue; i++) {
    for (auto value : values) {
      if (i < value) break;
      int res = memo[i - value] + 1;
      memo[i] = std::min(memo[i], res);
    }
  }

  return memo[targetValue] > targetValue ? -1 : memo[targetValue];
}

int main() {
  u_int16_t nTestes;

  std::cin >> nTestes;

  while (nTestes--) {
    int valorTarget, nValores;
    std::vector<int> valores;

    std::cin >> valorTarget >> nValores;

    while (nValores--) {
      int tmp;
      std::cin >> tmp;
      valores.push_back(tmp);
    }
    int res = findMinSteps(valorTarget, valores);
  }

  return 0;
}