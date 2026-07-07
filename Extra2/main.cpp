#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

struct Predio {
  int x, y;
};

struct Aresta {
  int origem, destino;
  double custo;
};

int encontraRepresentante(int predio, std::vector<int>& representantes) {
  if (representantes[predio] == predio) {
    return predio;
  }

  representantes[predio] =
      encontraRepresentante(representantes[predio], representantes);

  return representantes[predio];
}

bool uneConjuntos(int predioA, int predioB, std::vector<int>& representantes,
                  std::vector<int>& tamanhos) {
  int representanteA = encontraRepresentante(predioA, representantes);
  int representanteB = encontraRepresentante(predioB, representantes);

  if (representanteA == representanteB) {
    return false;
  }

  if (tamanhos[representanteA] < tamanhos[representanteB]) {
    std::swap(representanteA, representanteB);
  }

  representantes[representanteB] = representanteA;
  tamanhos[representanteA] += tamanhos[representanteB];

  return true;
}

double calculaDistancia(const Predio& predioA, const Predio& predioB) {
  long long diferencaX = predioA.x - predioB.x;
  long long diferencaY = predioA.y - predioB.y;

  return std::sqrt(diferencaX * diferencaX + diferencaY * diferencaY);
}

int main() {
  int nPredios;
  std::cin >> nPredios;

  std::vector<Predio> predios(nPredios + 1);

  for (int i = 1; i <= nPredios; i++) {
    std::cin >> predios[i].x >> predios[i].y;
  }

  std::vector<int> representantes(nPredios + 1);
  std::vector<int> tamanhos(nPredios + 1, 1);

  for (int i = 1; i <= nPredios; i++) {
    representantes[i] = i;
  }

  int nConexoesExistentes;
  std::cin >> nConexoesExistentes;

  for (int i = 0; i < nConexoesExistentes; i++) {
    int predioA, predioB;
    std::cin >> predioA >> predioB;
    uneConjuntos(predioA, predioB, representantes, tamanhos);
  }

  std::vector<Aresta> arestas;

  for (int i = 1; i <= nPredios; i++) {
    for (int j = i + 1; j <= nPredios; j++) {
      Aresta aresta;
      aresta.origem = i;
      aresta.destino = j;
      aresta.custo = calculaDistancia(predios[i], predios[j]);
      arestas.push_back(aresta);
    }
  }

  std::sort(arestas.begin(), arestas.end(),
            [](const Aresta& arestaA, const Aresta& arestaB) {
              return arestaA.custo < arestaB.custo;
            });

  double custoTotal = 0;

  for (const Aresta& aresta : arestas) {
    if (uneConjuntos(aresta.origem, aresta.destino, representantes, tamanhos)) {
      custoTotal += aresta.custo;
    }
  }

  std::cout << std::fixed << std::setprecision(3) << custoTotal << std::endl;

  return 0;
}
