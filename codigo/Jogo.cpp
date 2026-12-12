#include "Jogo.h"
#include "Solucionador.h"

bool jogarPeca(Tabuleiro &t, Pilha &historico, int peca) {
    if (!aplicarMovimento(t, peca)) {
        return false;
    }
    empilhar(historico, peca);
    return true;
}

bool desfazerMovimento(Tabuleiro &t, Pilha &historico) {
    int peca;
    if (!desempilhar(historico, peca)) {
        return false;
    }
    aplicarMovimento(t, peca);   // sempre valido: a peca esta ao lado do vazio
    return true;
}

int proximoMovimento(const Tabuleiro &t) {
    if (estaResolvido(t)) {
        return 0;
    }
    Solucao s;
    criarSolucao(s);
    int movimento = -1;
    if (resolver(t, s) != ESTRATEGIA_NENHUMA && s.quantidade > 0) {
        movimento = s.movimentos[0];
    }
    liberarSolucao(s);
    return movimento;
}

bool pecaExiste(const Tabuleiro &t, int peca) {
    return peca >= 1 && peca <= t.n * t.n - 1;
}
