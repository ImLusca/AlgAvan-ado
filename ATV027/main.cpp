#include <iostream>

long long calculaMdcEstendido(long long a, long long b, long long& x,
                              long long& y) {
  if (b == 0) {
    x = 1;
    y = 0;
    return a;
  }

  long long xAnterior, yAnterior;
  long long mdc = calculaMdcEstendido(b, a % b, xAnterior, yAnterior);

  x = yAnterior;
  y = xAnterior - (a / b) * yAnterior;

  return mdc;
}

long long calculaInversoModular(long long a, long long m) {
  long long x, y;
  long long mdc = calculaMdcEstendido(a, m, x, y);

  if (mdc != 1) return -1;

  return (x % m + m) % m;
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int nCasos;
  if (!(std::cin >> nCasos)) {
    return 0;
  }

  for (int i = 0; i < nCasos; i++) {
    long long a, m;
    std::cin >> a >> m;

    std::cout << calculaInversoModular(a, m) << std::endl;
  }

  return 0;
}
