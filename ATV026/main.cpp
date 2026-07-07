#include <iostream>

long long calculaMdc(long long a, long long b)
{
  while (b != 0)
  {
    long long resto = a % b;
    a = b;
    b = resto;
  }

  return a;
}

int main()
{
  int nPares;
  if (!(std::cin >> nPares))
  {
    return 0;
  }

  for (int i = 0; i < nPares; i++)
  {
    long long a, b;
    std::cin >> a >> b;

    long long mdc = calculaMdc(a, b);
    long long mmc = (a / mdc) * b;

    std::cout << mdc << " " << mmc << std::endl;
  }

  return 0;
}
