// Testes do modo jogar: desfazer com a Pilha (volta exatamente ao estado
// anterior) e dica (movimento valido que aproxima da solucao).
#include "Jogo.h"
#include "Tabuleiro.h"
#include "Pilha.h"
#include "Solucionador.h"
#include <iostream>
#include <cstdlib>
using namespace std;

int totalVerificacoes = 0;
int totalFalhas = 0;

void verificar(bool condicao, const char *descricao) {
    totalVerificacoes++;
    if (!condicao) {
        totalFalhas++;
        cout << "  [FALHOU] " << descricao << "\n";
    }
}

// Compara as pecas e tambem o indice do vazio.
bool estadosIguais(const Tabuleiro &a, const Tabuleiro &b) {
    if (a.n != b.n || a.vazio != b.vazio) {
        return false;
    }
    for (int i = 0; i < a.n * a.n; i++) {
        if (a.pecas[i] != b.pecas[i]) {
            return false;
        }
    }
    return true;
}

bool contem(int v[], int qtd, int x) {
    for (int i = 0; i < qtd; i++) {
        if (v[i] == x) {
            return true;
        }
    }
    return false;
}

// Menor numero de movimentos ate a solucao (BFS). -1 se nao achar.
int distanciaMinima(const Tabuleiro &t) {
    Solucao s;
    criarSolucao(s);
    int distancia = -1;
    if (resolverBFS(t, s)) {
        distancia = s.quantidade;
    }
    liberarSolucao(s);
    return distancia;
}

void testeDesfazerUmMovimento() {
    cout << "== Desfazer um movimento ==\n";
    int estado[9] = {1, 2, 3, 4, 0, 5, 6, 7, 8};   // vazio no centro
    Tabuleiro t;
    criarTabuleiroComEstado(t, 3, estado);
    Tabuleiro antes;
    criarTabuleiroComEstado(antes, 3, t.pecas);
    Pilha historico;
    criarPilha(historico);

    verificar(jogarPeca(t, historico, 7), "mover a peca 7 (vizinha) funciona");
    verificar(historico.tamanho == 1, "o historico guarda 1 movimento");
    verificar(!estadosIguais(t, antes), "o tabuleiro mudou");
    verificar(desfazerMovimento(t, historico), "desfazer funciona");
    verificar(estadosIguais(t, antes), "voltou exatamente ao estado anterior (pecas e vazio)");
    verificar(pilhaVazia(historico), "o historico ficou vazio");

    liberarPilha(historico);
    destruirTabuleiro(antes);
    destruirTabuleiro(t);
}

void testeDesfazerSemHistorico() {
    cout << "== Desfazer sem nada no historico ==\n";
    Tabuleiro t;
    criarTabuleiro(t, 3);
    aplicarMovimento(t, 8);
    Tabuleiro antes;
    criarTabuleiroComEstado(antes, 3, t.pecas);
    Pilha historico;
    criarPilha(historico);

    verificar(!desfazerMovimento(t, historico), "desfazer com historico vazio falha");
    verificar(estadosIguais(t, antes), "e nao muda o tabuleiro");

    liberarPilha(historico);
    destruirTabuleiro(antes);
    destruirTabuleiro(t);
}

void testeMovimentoInvalidoNaoEntra() {
    cout << "== Movimento invalido nao entra no historico ==\n";
    int estado[9] = {1, 2, 3, 4, 0, 5, 6, 7, 8};
    Tabuleiro t;
    criarTabuleiroComEstado(t, 3, estado);
    Tabuleiro antes;
    criarTabuleiroComEstado(antes, 3, t.pecas);
    Pilha historico;
    criarPilha(historico);

    verificar(!jogarPeca(t, historico, 1), "peca 1 nao e vizinha do vazio: falha");
    verificar(!jogarPeca(t, historico, 99), "peca 99 nao existe: falha");
    verificar(pilhaVazia(historico), "nada foi empilhado");
    verificar(estadosIguais(t, antes), "o tabuleiro nao mudou");

    liberarPilha(historico);
    destruirTabuleiro(antes);
    destruirTabuleiro(t);
}

void testeDesfazerSequencia() {
    cout << "== Desfazer uma sequencia inteira (N = 2 a 6) ==\n";
    for (int n = 2; n <= 6; n++) {
        srand(500 + n);
        Tabuleiro t;
        criarTabuleiro(t, n);
        embaralhar(t, 30);

        // Guarda o estado antes de cada movimento para comparar na volta.
        const int QTD = 25;
        Tabuleiro *estados = new Tabuleiro[QTD];
        Pilha historico;
        criarPilha(historico);
        bool todosValidos = true;
        for (int i = 0; i < QTD; i++) {
            criarTabuleiroComEstado(estados[i], n, t.pecas);
            int mov[4];
            int qtd = movimentosValidos(t, mov);
            if (!jogarPeca(t, historico, mov[rand() % qtd])) {
                todosValidos = false;
            }
        }
        verificar(todosValidos, "os movimentos sorteados sao validos");
        verificar(historico.tamanho == QTD, "o historico guarda todos os movimentos");

        // Desfaz um por um: cada passo tem que voltar ao estado guardado.
        bool voltouCerto = true;
        for (int i = QTD - 1; i >= 0; i--) {
            if (!desfazerMovimento(t, historico) || !estadosIguais(t, estados[i])) {
                voltouCerto = false;
            }
        }
        verificar(voltouCerto, "cada desfazer volta exatamente ao estado anterior");
        verificar(pilhaVazia(historico), "no fim o historico esta vazio");

        for (int i = 0; i < QTD; i++) {
            destruirTabuleiro(estados[i]);
        }
        delete[] estados;
        liberarPilha(historico);
        destruirTabuleiro(t);
    }
}

void testeDicaResolvido() {
    cout << "== Dica em tabuleiro ja resolvido ==\n";
    Tabuleiro t;
    criarTabuleiro(t, 3);
    verificar(proximoMovimento(t) == 0, "resolvido: a dica devolve 0");
    destruirTabuleiro(t);
}

void testeDicaAproxima() {
    cout << "== Dica valida e que aproxima da solucao (2x2 e 3x3) ==\n";
    for (int n = 2; n <= 3; n++) {
        for (int semente = 1; semente <= 10; semente++) {
            srand(600 + 10 * n + semente);
            Tabuleiro t;
            criarTabuleiro(t, n);
            embaralhar(t, 40);

            int distanciaAntes = distanciaMinima(t);
            int dica = proximoMovimento(t);
            int mov[4];
            int qtd = movimentosValidos(t, mov);
            verificar(contem(mov, qtd, dica), "a dica e um movimento valido");
            verificar(aplicarMovimento(t, dica), "a dica pode ser aplicada");
            verificar(distanciaMinima(t) == distanciaAntes - 1,
                      "depois da dica falta 1 movimento a menos");
            destruirTabuleiro(t);
        }
    }
}

void testeSeguirDicas() {
    cout << "== Seguindo so as dicas o 3x3 fica resolvido no minimo ==\n";
    srand(777);
    Tabuleiro t;
    criarTabuleiro(t, 3);
    embaralhar(t, 60);
    int minimo = distanciaMinima(t);
    int passos = 0;
    while (!estaResolvido(t) && passos <= minimo) {
        aplicarMovimento(t, proximoMovimento(t));
        passos++;
    }
    verificar(estaResolvido(t), "o tabuleiro ficou resolvido");
    verificar(passos == minimo, "usou exatamente o numero minimo de movimentos");
    destruirTabuleiro(t);
}

void testeDicaCamadas() {
    cout << "== Dica valida tambem no 4x4, 5x5 e 6x6 (camadas) ==\n";
    for (int n = 4; n <= 6; n++) {
        srand(700 + n);
        Tabuleiro t;
        criarTabuleiro(t, n);
        embaralhar(t, 200);
        int dica = proximoMovimento(t);
        int mov[4];
        int qtd = movimentosValidos(t, mov);
        verificar(contem(mov, qtd, dica), "a dica e um movimento valido");
        destruirTabuleiro(t);
    }
}

int main() {
    cout << "Executando testes do modo jogar (desfazer e dica)\n\n";
    testeDesfazerUmMovimento();
    testeDesfazerSemHistorico();
    testeMovimentoInvalidoNaoEntra();
    testeDesfazerSequencia();
    testeDicaResolvido();
    testeDicaAproxima();
    testeSeguirDicas();
    testeDicaCamadas();

    cout << "\n------------------------------------------\n";
    cout << "Verificacoes: " << totalVerificacoes
         << "  |  Falhas: " << totalFalhas << "\n";
    if (totalFalhas == 0) {
        cout << "RESULTADO: TODOS OS TESTES PASSARAM\n";
        return 0;
    }
    cout << "RESULTADO: HOUVE FALHAS\n";
    return 1;
}
