// Acha os movimentos que resolvem o tabuleiro. Cada movimento e o valor da
// peca que desliza para o vazio (o mesmo que aplicarMovimento recebe).
//   N = 2 e 3     -> BFS completa (Fila + Hash)
//   N = 4, 5 e 6  -> camadas (arruma linha de cima e coluna da esquerda e
//                    repete; cada encaixe e uma BFS pequena)
// As duas usam a Pilha para montar a sequencia final.
#ifndef SOLUCIONADOR_H
#define SOLUCIONADOR_H

#include "Tabuleiro.h"

// Vetor dinamico de movimentos que dobra de tamanho quando enche.
struct Solucao {
    int *movimentos;
    int quantidade;
    int capacidade;
};

void criarSolucao(Solucao &s);
void adicionarMovimento(Solucao &s, int movimento);
void liberarSolucao(Solucao &s);

// As duas funcoes abaixo nao alteram 't' e devolvem true se acharam a solucao.

// Menor numero de movimentos. So para N <= 4 (usada em N = 2 e 3; no 4x4
// os estados sao demais para a memoria).
bool resolverBFS(const Tabuleiro &t, Solucao &s);

// Qualquer N >= 2. Rapida, mas nao garante o menor numero de movimentos.
bool resolverCamadas(const Tabuleiro &t, Solucao &s);

const int ESTRATEGIA_NENHUMA = 0;
const int ESTRATEGIA_BFS = 1;
const int ESTRATEGIA_CAMADAS = 2;

// Escolhe a estrategia pelo N e devolve o codigo da que resolveu.
int resolver(const Tabuleiro &t, Solucao &s);

const char *nomeEstrategia(int estrategia);

#endif
