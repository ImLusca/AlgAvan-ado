#include <algorithm>
#include <iostream>
#include <limits>
#include <queue>
#include <vector>

struct Aresta {
  int destino;
  int reversa;
  long long capacidade;
};

class Dinic {
 public:
  explicit Dinic(int quantidadeVertices)
      : grafo(quantidadeVertices),
        nivel(quantidadeVertices),
        proximaAresta(quantidadeVertices) {}

  void adicionaAresta(int origem, int destino, long long capacidade) {
    Aresta direta = {destino, static_cast<int>(grafo[destino].size()),
                     capacidade};
    Aresta reversa = {origem, static_cast<int>(grafo[origem].size()), 0};

    grafo[origem].push_back(direta);
    grafo[destino].push_back(reversa);
  }

  long long calculaFluxoMaximo(int origem, int destino) {
    long long fluxoMaximo = 0;
    const long long INFINITO = std::numeric_limits<long long>::max() / 4;

    while (constroiNiveis(origem, destino)) {
      std::fill(proximaAresta.begin(), proximaAresta.end(), 0);

      while (true) {
        long long fluxo = enviaFluxo(origem, destino, INFINITO);
        if (fluxo == 0) {
          break;
        }
        fluxoMaximo += fluxo;
      }
    }

    return fluxoMaximo;
  }

 private:
  std::vector<std::vector<Aresta>> grafo;
  std::vector<int> nivel;
  std::vector<int> proximaAresta;

  bool constroiNiveis(int origem, int destino) {
    std::fill(nivel.begin(), nivel.end(), -1);

    std::queue<int> fila;
    nivel[origem] = 0;
    fila.push(origem);

    while (!fila.empty()) {
      int atual = fila.front();
      fila.pop();

      for (const Aresta& aresta : grafo[atual]) {
        if (aresta.capacidade > 0 && nivel[aresta.destino] == -1) {
          nivel[aresta.destino] = nivel[atual] + 1;
          fila.push(aresta.destino);
        }
      }
    }

    return nivel[destino] != -1;
  }

  long long enviaFluxo(int atual, int destino, long long fluxoDisponivel) {
    if (atual == destino) {
      return fluxoDisponivel;
    }

    for (int& i = proximaAresta[atual];
         i < static_cast<int>(grafo[atual].size()); i++) {
      Aresta& aresta = grafo[atual][i];

      if (aresta.capacidade <= 0 || nivel[aresta.destino] != nivel[atual] + 1) {
        continue;
      }

      long long fluxoEnviado =
          enviaFluxo(aresta.destino, destino,
                     std::min(fluxoDisponivel, aresta.capacidade));

      if (fluxoEnviado > 0) {
        aresta.capacidade -= fluxoEnviado;
        grafo[aresta.destino][aresta.reversa].capacidade += fluxoEnviado;
        return fluxoEnviado;
      }
    }

    return 0;
  }
};

int main() {
  int quantidadeCentros, quantidadeRotas;
  std::cin >> quantidadeCentros >> quantidadeRotas;

  int origem, destino;
  std::cin >> origem >> destino;
  origem--;
  destino--;

  Dinic dinic(quantidadeCentros);

  for (int i = 0; i < quantidadeRotas; i++) {
    int u, v;
    long long capacidade;
    std::cin >> u >> v >> capacidade;
    dinic.adicionaAresta(u - 1, v - 1, capacidade);
  }

  std::cout << dinic.calculaFluxoMaximo(origem, destino) << std::endl;

  return 0;
}
