#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>

int findMinSteps(int targetValue, const std::vector<int>& values,
                 std::vector<int>& memo) {
  if (targetValue == 0) return 0;
  if (targetValue < 0) return INT_MAX;
  if (memo[targetValue] != -1) return memo[targetValue];

  int minSteps = INT_MAX;
  for (int value : values) {
    int res = findMinSteps(targetValue - value, values, memo);

    if (res == INT_MAX) continue;

    minSteps = std::min(minSteps, res + 1);
  }
  return memo[targetValue] = minSteps;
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

    std::vector<int> minValTarget(valorTarget, -1);

    int res = findMinSteps(valorTarget, valores, minValTarget);
  }

  return 0;
}