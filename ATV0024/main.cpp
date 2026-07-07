#include <iomanip>
#include <iostream>
#include <vector>

struct InteiroGrande
{
  static const int base = 1000000000;
  std::vector<int> digitos;

  InteiroGrande(long long valor = 0)
  {
    while (valor > 0)
    {
      digitos.push_back(valor % base);
      valor /= base;
    }
  }

  InteiroGrande& operator+=(const InteiroGrande& outro)
  {
    long long vaiUm = 0;

    if (digitos.size() < outro.digitos.size())
    {
      digitos.resize(outro.digitos.size(), 0);
    }

    for (int i = 0; i < static_cast<int>(digitos.size()); i++)
    {
      long long soma = vaiUm + digitos[i];

      if (i < static_cast<int>(outro.digitos.size()))
      {
        soma += outro.digitos[i];
      }

      digitos[i] = soma % base;
      vaiUm = soma / base;
    }

    if (vaiUm > 0)
    {
      digitos.push_back(vaiUm);
    }

    return *this;
  }
};

std::ostream& operator<<(std::ostream& saida, const InteiroGrande& numero)
{
  if (numero.digitos.empty())
  {
    saida << 0;
    return saida;
  }

  int ultimoDigito = numero.digitos.size() - 1;
  saida << numero.digitos[ultimoDigito];

  for (int i = ultimoDigito - 1; i >= 0; i--)
  {
    saida << std::setw(9) << std::setfill('0') << numero.digitos[i];
  }

  return saida;
}

struct Celula
{
  int linha;
  int coluna;
};

const int tamanhoTabuleiro = 9;
const int todosNumeros = (1 << tamanhoTabuleiro) - 1;

int tabuleiro[tamanhoTabuleiro][tamanhoTabuleiro];
int mascarasLinhas[tamanhoTabuleiro];
int mascarasColunas[tamanhoTabuleiro];
int mascarasCaixas[tamanhoTabuleiro];
std::vector<Celula> celulasVazias;

int calculaCaixa(int linha, int coluna)
{
  return (linha / 3) * 3 + coluna / 3;
}

int calculaPossibilidades(int linha, int coluna)
{
  int caixa = calculaCaixa(linha, coluna);
  int numerosUsados =
      mascarasLinhas[linha] | mascarasColunas[coluna] | mascarasCaixas[caixa];

  return todosNumeros & ~numerosUsados;
}

InteiroGrande contaSolucoes(int posicao)
{
  if (posicao == static_cast<int>(celulasVazias.size()))
  {
    return InteiroGrande(1);
  }

  int melhorIndice = posicao;
  int melhorMascara = 0;
  int menorQuantidade = tamanhoTabuleiro + 1;

  for (int i = posicao; i < static_cast<int>(celulasVazias.size()); i++)
  {
    int linha = celulasVazias[i].linha;
    int coluna = celulasVazias[i].coluna;
    int possibilidades = calculaPossibilidades(linha, coluna);
    int quantidade = __builtin_popcount(possibilidades);

    if (quantidade == 0)
    {
      return InteiroGrande(0);
    }

    if (quantidade < menorQuantidade)
    {
      melhorIndice = i;
      melhorMascara = possibilidades;
      menorQuantidade = quantidade;

      if (quantidade == 1)
      {
        break;
      }
    }
  }

  std::swap(celulasVazias[posicao], celulasVazias[melhorIndice]);

  int linha = celulasVazias[posicao].linha;
  int coluna = celulasVazias[posicao].coluna;
  int caixa = calculaCaixa(linha, coluna);
  InteiroGrande total = 0;

  while (melhorMascara != 0)
  {
    int bitNumero = melhorMascara & -melhorMascara;
    melhorMascara -= bitNumero;

    tabuleiro[linha][coluna] = __builtin_ctz(bitNumero) + 1;
    mascarasLinhas[linha] |= bitNumero;
    mascarasColunas[coluna] |= bitNumero;
    mascarasCaixas[caixa] |= bitNumero;

    total += contaSolucoes(posicao + 1);

    mascarasLinhas[linha] ^= bitNumero;
    mascarasColunas[coluna] ^= bitNumero;
    mascarasCaixas[caixa] ^= bitNumero;
    tabuleiro[linha][coluna] = 0;
  }

  std::swap(celulasVazias[posicao], celulasVazias[melhorIndice]);

  return total;
}

int main()
{
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int nDicas;
  if (!(std::cin >> nDicas))
  {
    return 0;
  }

  bool valido = true;

  for (int i = 0; i < nDicas; i++)
  {
    int linha, coluna, numero;
    std::cin >> linha >> coluna >> numero;

    linha--;
    coluna--;

    if (tabuleiro[linha][coluna] != 0)
    {
      if (tabuleiro[linha][coluna] != numero)
      {
        valido = false;
      }

      continue;
    }

    int caixa = calculaCaixa(linha, coluna);
    int bitNumero = 1 << (numero - 1);

    if ((mascarasLinhas[linha] & bitNumero) ||
        (mascarasColunas[coluna] & bitNumero) ||
        (mascarasCaixas[caixa] & bitNumero))
    {
      valido = false;
      continue;
    }

    tabuleiro[linha][coluna] = numero;
    mascarasLinhas[linha] |= bitNumero;
    mascarasColunas[coluna] |= bitNumero;
    mascarasCaixas[caixa] |= bitNumero;
  }

  if (!valido)
  {
    std::cout << 0 << std::endl;
    return 0;
  }

  for (int linha = 0; linha < tamanhoTabuleiro; linha++)
  {
    for (int coluna = 0; coluna < tamanhoTabuleiro; coluna++)
    {
      if (tabuleiro[linha][coluna] == 0)
      {
        celulasVazias.push_back({linha, coluna});
      }
    }
  }

  std::cout << contaSolucoes(0) << std::endl;

  return 0;
}
