#include "Passos.h"
#include <fstream>
#include <cstdio>
#include <cstdlib>

// Criar pasta nao faz parte do C++14: cada sistema tem a sua funcao.
// O #ifdef escolhe na compilacao qual usar (_WIN32 so existe no Windows).
#ifdef _WIN32
#include <direct.h>      // _mkdir
#else
#include <sys/stat.h>    // mkdir
#endif
using namespace std;

int quantidadeDigitos(int numero) {
    int digitos = 1;
    while (numero >= 10) {
        numero = numero / 10;
        digitos++;
    }
    return digitos;
}

// Copia 'texto' para saida[pos...]. Devolve false se nao couber (deixando
// espaco para o '\0' do fim).
static bool acrescentar(char saida[], int &pos, int tamanhoSaida, const char *texto) {
    for (int i = 0; texto[i] != '\0'; i++) {
        if (pos >= tamanhoSaida - 1) {
            return false;
        }
        saida[pos] = texto[i];
        pos++;
    }
    return true;
}

bool montarNomeArquivo(const char *pasta, const char *prefixo, int numero, int maior,
                       char saida[], int tamanhoSaida) {
    if (tamanhoSaida < 1 || numero < 0) {
        return false;
    }
    int digitos = quantidadeDigitos(maior);
    if (digitos < 3) {
        digitos = 3;
    }
    if (quantidadeDigitos(numero) > digitos) {
        digitos = quantidadeDigitos(numero);
    }

    // Numero com zeros a esquerda, escrito de tras para frente.
    char numeroTexto[16];
    int resto = numero;
    for (int i = digitos - 1; i >= 0; i--) {
        numeroTexto[i] = (char)('0' + resto % 10);
        resto = resto / 10;
    }
    numeroTexto[digitos] = '\0';

    int pos = 0;
    bool ok = true;
    if (pasta[0] != '\0') {
        ok = acrescentar(saida, pos, tamanhoSaida, pasta) &&
             acrescentar(saida, pos, tamanhoSaida, "/");
    }
    ok = ok && acrescentar(saida, pos, tamanhoSaida, prefixo) &&
         acrescentar(saida, pos, tamanhoSaida, numeroTexto) &&
         acrescentar(saida, pos, tamanhoSaida, ".ppm");
    saida[pos] = '\0';
    return ok;
}

bool nomeArquivoPasso(const char *pasta, int numero, int totalPassos,
                      char saida[], int tamanhoSaida) {
    return montarNomeArquivo(pasta, "passo_", numero, totalPassos, saida, tamanhoSaida);
}

bool prepararPasta(const char *pasta) {
    // Se a pasta ja existir, a funcao so devolve erro e nada muda.
#ifdef _WIN32
    _mkdir(pasta);
#else
    mkdir(pasta, 0755);
#endif
    // Confere de verdade: tenta gravar um arquivo de teste dentro dela.
    char teste[TAMANHO_NOME_ARQUIVO];
    int pos = 0;
    if (!acrescentar(teste, pos, TAMANHO_NOME_ARQUIVO, pasta) ||
        !acrescentar(teste, pos, TAMANHO_NOME_ARQUIVO, "/teste_gravacao.tmp")) {
        return false;
    }
    teste[pos] = '\0';
    ofstream arq(teste);
    if (!arq.is_open()) {
        return false;
    }
    arq.close();
    remove(teste);
    return true;
}

double tamanhoAproximadoPPM(int largura, int altura) {
    return 12.0 * largura * altura;
}

bool salvarImagemPasso(const Imagem pecas[], const Tabuleiro &t, const char *pasta,
                       int numero, int totalPassos) {
    char nome[TAMANHO_NOME_ARQUIVO];
    if (!nomeArquivoPasso(pasta, numero, totalPassos, nome, TAMANHO_NOME_ARQUIVO)) {
        return false;
    }
    Imagem img;
    montarImagem(pecas, t, img);
    bool ok = salvarPPM(nome, img);
    liberarImagem(img);
    return ok;
}
