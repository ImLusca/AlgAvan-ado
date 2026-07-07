#include <algorithm>
#include <iostream>
#include <vector>

struct Manutencao {
  long long inicio;
  long long fim;
  long long prioridade;
};

struct Resultado {
  int quantidade;
  long long prioridade;
};

bool ehMelhor(const Resultado& atual, const Resultado& melhor) {
  if (atual.quantidade != melhor.quantidade) {
    return atual.quantidade > melhor.quantidade;
  }
  return atual.prioridade > melhor.prioridade;
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int quantidadeManutencoes;
  std::cin >> quantidadeManutencoes;

  std::vector<Manutencao> manutencoes(quantidadeManutencoes);
  for (Manutencao& manutencao : manutencoes) {
    std::cin >> manutencao.inicio >> manutencao.fim >> manutencao.prioridade;
  }

  std::sort(manutencoes.begin(), manutencoes.end(),
            [](const Manutencao& a, const Manutencao& b) {
              if (a.fim != b.fim) return a.fim < b.fim;
              return a.inicio < b.inicio;
            });

  std::vector<long long> fins(quantidadeManutencoes);
  for (int i = 0; i < quantidadeManutencoes; i++) {
    fins[i] = manutencoes[i].fim;
  }

  std::vector<Resultado> dp(quantidadeManutencoes + 1, {0, 0});

  for (int i = 1; i <= quantidadeManutencoes; i++) {
    const Manutencao& atual = manutencoes[i - 1];
    int anterior =
        std::upper_bound(fins.begin(), fins.begin() + i - 1, atual.inicio) -
        fins.begin();

    Resultado escolhendoAtual = {dp[anterior].quantidade + 1,
                                 dp[anterior].prioridade + atual.prioridade};

    dp[i] = dp[i - 1];
    if (ehMelhor(escolhendoAtual, dp[i])) {
      dp[i] = escolhendoAtual;
    }
  }

  std::cout << dp[quantidadeManutencoes].quantidade << " "
            << dp[quantidadeManutencoes].prioridade << std::endl;

  return 0;
}
