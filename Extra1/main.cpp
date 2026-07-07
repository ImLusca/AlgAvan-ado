#include <algorithm>
#include <iostream>
#include <vector>

const int modulo = 1000000007;

int consultaSoma(int posicao, const std::vector<int>& arvore) {
  int soma = 0;

  while (posicao > 0) {
    soma = (soma + arvore[posicao]) % modulo;
    posicao -= posicao & -posicao;
  }

  return soma;
}

void atualizaSoma(int posicao, int valor, std::vector<int>& arvore) {
  while (posicao < (int)arvore.size()) {
    arvore[posicao] = (arvore[posicao] + valor) % modulo;
    posicao += posicao & -posicao;
  }
}

int main() {
  int nLivros;
  std::cin >> nLivros;

  std::vector<long long> livros(nLivros);
  std::vector<long long> valoresOrdenados;
  valoresOrdenados.reserve(nLivros);

  for (int i = 0; i < nLivros; i++) {
    std::cin >> livros[i];
    valoresOrdenados.push_back(livros[i]);
  }

  std::sort(valoresOrdenados.begin(), valoresOrdenados.end());
  valoresOrdenados.erase(
      std::unique(valoresOrdenados.begin(), valoresOrdenados.end()),
      valoresOrdenados.end());

  std::vector<int> somas(valoresOrdenados.size() + 1, 0);
  int totalSequencias = 0;

  for (long long livro : livros) {
    int posicao = std::lower_bound(valoresOrdenados.begin(),
                                   valoresOrdenados.end(), livro) -
                  valoresOrdenados.begin() + 1;
    int sequenciasTerminandoAqui =
        (consultaSoma(posicao - 1, somas) + 1) % modulo;

    atualizaSoma(posicao, sequenciasTerminandoAqui, somas);
    totalSequencias = (totalSequencias + sequenciasTerminandoAqui) % modulo;
  }

  std::cout << totalSequencias << std::endl;

  return 0;
}
