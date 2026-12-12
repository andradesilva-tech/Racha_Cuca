// Logica do modo jogar (o usuario move as pecas). Nao escreve nada na tela:
// o main cuida da conversa com o usuario, e estas funcoes podem ser testadas.
#ifndef JOGO_H
#define JOGO_H

#include "Tabuleiro.h"
#include "Pilha.h"

// Move a peca para o vazio e guarda o movimento no historico.
// Devolve false (sem mudar nada) se o movimento for invalido.
bool jogarPeca(Tabuleiro &t, Pilha &historico, int peca);

// Desfaz o ultimo movimento: tira a peca do topo da pilha e move ela de
// novo. Como o vazio ficou exatamente onde ela estava, ela volta para la.
// Devolve false se o historico estiver vazio.
bool desfazerMovimento(Tabuleiro &t, Pilha &historico);

// Dica: roda o solucionador a partir do estado atual e devolve so o primeiro
// movimento. Devolve 0 se ja estiver resolvido e -1 se nao achar solucao.
int proximoMovimento(const Tabuleiro &t);

// true se 'peca' e o numero de uma peca do tabuleiro (de 1 a n*n-1).
bool pecaExiste(const Tabuleiro &t, int peca);

#endif
