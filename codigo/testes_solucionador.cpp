// Testes das estrategias de solucao: todo movimento tem que ser valido e o
// tabuleiro tem que terminar resolvido.
#include "Tabuleiro.h"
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

// Aplica a solucao numa copia, para nao alterar o tabuleiro original.
bool solucaoValida(const Tabuleiro &inicial, const Solucao &s) {
    Tabuleiro copia;
    criarTabuleiroComEstado(copia, inicial.n, inicial.pecas);
    bool ok = true;
    for (int i = 0; i < s.quantidade && ok; i++) {
        if (!aplicarMovimento(copia, s.movimentos[i])) {
            ok = false;
        }
    }
    if (ok && !estaResolvido(copia)) {
        ok = false;
    }
    destruirTabuleiro(copia);
    return ok;
}

void testeJaResolvido() {
    cout << "== Tabuleiro ja resolvido: 0 movimentos ==\n";
    Tabuleiro t;
    Solucao s;

    criarTabuleiro(t, 3);
    criarSolucao(s);
    verificar(resolverBFS(t, s) && s.quantidade == 0, "BFS em 3x3 resolvido: 0 movimentos");
    liberarSolucao(s);
    destruirTabuleiro(t);

    criarTabuleiro(t, 4);
    criarSolucao(s);
    verificar(resolverCamadas(t, s) && s.quantidade == 0, "camadas em 4x4 resolvido: 0 movimentos");
    liberarSolucao(s);
    destruirTabuleiro(t);

    criarTabuleiro(t, 5);
    criarSolucao(s);
    verificar(resolverCamadas(t, s) && s.quantidade == 0, "camadas em 5x5 resolvido: 0 movimentos");
    liberarSolucao(s);
    destruirTabuleiro(t);
}

void testeUmMovimento() {
    cout << "== A um movimento da solucao ==\n";
    Tabuleiro t;
    criarTabuleiro(t, 3);
    aplicarMovimento(t, 8);                    // tira o 8 do lugar
    Solucao s;
    criarSolucao(s);
    verificar(resolverBFS(t, s), "BFS acha a solucao");
    verificar(s.quantidade == 1, "a solucao tem exatamente 1 movimento");
    verificar(s.quantidade == 1 && s.movimentos[0] == 8, "o movimento e devolver o 8");
    liberarSolucao(s);
    destruirTabuleiro(t);
}

void testeBFS() {
    cout << "== BFS para N = 2 e 3 ==\n";
    for (int n = 2; n <= 3; n++) {
        for (int semente = 1; semente <= 10; semente++) {
            srand(semente);
            Tabuleiro t;
            criarTabuleiro(t, n);
            embaralhar(t, 40);
            Solucao s;
            criarSolucao(s);
            verificar(resolverBFS(t, s), "BFS encontra a solucao");
            verificar(solucaoValida(t, s), "BFS: movimentos validos e tabuleiro resolvido");
            liberarSolucao(s);
            destruirTabuleiro(t);
        }
    }
}

void testeBFSMinima() {
    cout << "== BFS acha a solucao minima (3x3) ==\n";
    // O proprio embaralhamento (ao contrario) ja e uma solucao; a da BFS,
    // por ser a menor, nunca pode ser mais longa que ele. E as camadas,
    // que nao sao otimas, nunca podem ser mais curtas que a BFS.
    for (int semente = 1; semente <= 10; semente++) {
        srand(100 + semente);
        Tabuleiro t;
        criarTabuleiro(t, 3);
        int feitos = embaralhar(t, 60);
        Solucao sBFS, sCamadas;
        criarSolucao(sBFS);
        criarSolucao(sCamadas);
        resolverBFS(t, sBFS);
        resolverCamadas(t, sCamadas);
        verificar(sBFS.quantidade <= feitos, "BFS nao usa mais movimentos que o embaralhamento");
        verificar(sBFS.quantidade <= sCamadas.quantidade, "BFS nunca e mais longa que as camadas");
        liberarSolucao(sBFS);
        liberarSolucao(sCamadas);
        destruirTabuleiro(t);
    }
}

void testeCamadas() {
    cout << "== Camadas para N = 4, 5 e 6 (e tambem 3, para conferir) ==\n";
    for (int n = 3; n <= 6; n++) {
        for (int semente = 1; semente <= 8; semente++) {
            srand(300 + 10 * n + semente);
            Tabuleiro t;
            criarTabuleiro(t, n);
            embaralhar(t, 500);
            Solucao s;
            criarSolucao(s);
            verificar(resolverCamadas(t, s), "camadas encontra a solucao");
            verificar(solucaoValida(t, s), "camadas: movimentos validos e tabuleiro resolvido");
            liberarSolucao(s);
            destruirTabuleiro(t);
        }
    }
}

void testeResolverEscolhe() {
    cout << "== resolver() escolhe a estrategia certa para cada N ==\n";
    // Estrategia esperada para N = 2, 3, 4, 5 e 6 (posicao 0 = N 2).
    int esperada[5] = {ESTRATEGIA_BFS, ESTRATEGIA_BFS, ESTRATEGIA_CAMADAS,
                       ESTRATEGIA_CAMADAS, ESTRATEGIA_CAMADAS};
    for (int n = 2; n <= 6; n++) {
        srand(400 + n);
        Tabuleiro t;
        criarTabuleiro(t, n);
        embaralhar(t, 40);
        Solucao s;
        criarSolucao(s);
        int estrategia = resolver(t, s);
        verificar(estrategia == esperada[n - 2], "resolver usa a estrategia certa para o N");
        verificar(solucaoValida(t, s), "resolver: solucao valida");
        liberarSolucao(s);
        destruirTabuleiro(t);
    }
}

void testeLimites() {
    cout << "== BFS completa recusa N maior que 4 ==\n";
    Tabuleiro t;
    criarTabuleiro(t, 5);
    Solucao s;
    criarSolucao(s);
    verificar(!resolverBFS(t, s), "BFS recusa 5x5");
    liberarSolucao(s);
    destruirTabuleiro(t);
}

int main() {
    cout << "Executando testes do Solucionador\n\n";
    testeJaResolvido();
    testeUmMovimento();
    testeBFS();
    testeBFSMinima();
    testeCamadas();
    testeResolverEscolhe();
    testeLimites();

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
