// Testes dos nomes dos arquivos de passo (passos/passo_000.ppm, ...) e da
// preparacao da pasta.
#include "Passos.h"
#include <iostream>
#ifdef _WIN32
#include <direct.h>      // _rmdir
#else
#include <unistd.h>      // rmdir
#endif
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

// true se os dois textos sao iguais, caractere por caractere.
bool textosIguais(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return false;
        }
        i++;
    }
    return a[i] == b[i];
}

void testeQuantidadeDigitos() {
    cout << "== Quantidade de digitos ==\n";
    verificar(quantidadeDigitos(0) == 1, "0 tem 1 digito");
    verificar(quantidadeDigitos(9) == 1, "9 tem 1 digito");
    verificar(quantidadeDigitos(10) == 2, "10 tem 2 digitos");
    verificar(quantidadeDigitos(999) == 3, "999 tem 3 digitos");
    verificar(quantidadeDigitos(1000) == 4, "1000 tem 4 digitos");
}

void testeNomesTresDigitos() {
    cout << "== Nomes com 3 digitos ==\n";
    char nome[TAMANHO_NOME_ARQUIVO];
    verificar(nomeArquivoPasso("passos", 0, 24, nome, TAMANHO_NOME_ARQUIVO) &&
              textosIguais(nome, "passos/passo_000.ppm"), "passo 0 -> passos/passo_000.ppm");
    verificar(nomeArquivoPasso("passos", 7, 24, nome, TAMANHO_NOME_ARQUIVO) &&
              textosIguais(nome, "passos/passo_007.ppm"), "passo 7 -> passos/passo_007.ppm");
    verificar(nomeArquivoPasso("passos", 24, 24, nome, TAMANHO_NOME_ARQUIVO) &&
              textosIguais(nome, "passos/passo_024.ppm"), "passo 24 -> passos/passo_024.ppm");
    verificar(nomeArquivoPasso("passos", 123, 150, nome, TAMANHO_NOME_ARQUIVO) &&
              textosIguais(nome, "passos/passo_123.ppm"), "passo 123 -> passos/passo_123.ppm");
}

void testeNomesMaisDigitos() {
    cout << "== Mais de 999 passos: todos os nomes ganham mais digitos ==\n";
    char nome[TAMANHO_NOME_ARQUIVO];
    verificar(nomeArquivoPasso("passos", 5, 1200, nome, TAMANHO_NOME_ARQUIVO) &&
              textosIguais(nome, "passos/passo_0005.ppm"), "passo 5 de 1200 -> passo_0005");
    verificar(nomeArquivoPasso("passos", 1200, 1200, nome, TAMANHO_NOME_ARQUIVO) &&
              textosIguais(nome, "passos/passo_1200.ppm"), "passo 1200 de 1200 -> passo_1200");
}

void testeOutrosFormatos() {
    cout << "== Sem pasta, outro prefixo e nome que nao cabe ==\n";
    char nome[TAMANHO_NOME_ARQUIVO];
    verificar(nomeArquivoPasso("", 3, 10, nome, TAMANHO_NOME_ARQUIVO) &&
              textosIguais(nome, "passo_003.ppm"), "sem pasta nao poe a barra");
    verificar(montarNomeArquivo("", "jogo_mov_", 42, 42, nome, TAMANHO_NOME_ARQUIVO) &&
              textosIguais(nome, "jogo_mov_042.ppm"), "prefixo do modo jogar");
    verificar(montarNomeArquivo("saida/passos", "passo_", 1, 9, nome, TAMANHO_NOME_ARQUIVO) &&
              textosIguais(nome, "saida/passos/passo_001.ppm"), "pasta com subpasta");

    char pequeno[10];
    verificar(!nomeArquivoPasso("passos", 1, 9, pequeno, 10), "nome maior que o espaco: falha");
    bool terminado = false;
    for (int i = 0; i < 10; i++) {
        if (pequeno[i] == '\0') {
            terminado = true;
        }
    }
    verificar(terminado, "e o texto fica terminado com '\\0' dentro do espaco");
}

void testeOrdemDosNomes() {
    cout << "== Os nomes ficam em ordem alfabetica = ordem dos passos ==\n";
    char anterior[TAMANHO_NOME_ARQUIVO];
    char atual[TAMANHO_NOME_ARQUIVO];
    bool emOrdem = true;
    nomeArquivoPasso("passos", 0, 150, anterior, TAMANHO_NOME_ARQUIVO);
    for (int i = 1; i <= 150; i++) {
        nomeArquivoPasso("passos", i, 150, atual, TAMANHO_NOME_ARQUIVO);
        // Compara caractere a caractere: o atual tem que vir depois do anterior.
        int k = 0;
        while (anterior[k] != '\0' && anterior[k] == atual[k]) {
            k++;
        }
        if (anterior[k] >= atual[k]) {
            emOrdem = false;
        }
        for (k = 0; atual[k] != '\0'; k++) {
            anterior[k] = atual[k];
        }
        anterior[k] = '\0';
    }
    verificar(emOrdem, "passo_000 ... passo_150 em ordem");
}

void testePrepararPasta() {
    cout << "== Preparar a pasta (cria se nao existir) ==\n";
    verificar(prepararPasta("pasta_teste_passos"), "cria a pasta e consegue gravar nela");
    verificar(prepararPasta("pasta_teste_passos"), "chamar de novo com a pasta ja existindo funciona");
    verificar(!prepararPasta("pasta_que_nao_existe/sub/outra"),
              "subpastas que nao existem: avisa que nao deu");
    // Apaga a pasta de teste (vazia: o arquivo de teste ja foi removido).
#ifdef _WIN32
    _rmdir("pasta_teste_passos");
#else
    rmdir("pasta_teste_passos");
#endif
}

int main() {
    cout << "Executando testes dos arquivos de passo\n\n";
    testeQuantidadeDigitos();
    testeNomesTresDigitos();
    testeNomesMaisDigitos();
    testeOutrosFormatos();
    testeOrdemDosNomes();
    testePrepararPasta();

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
