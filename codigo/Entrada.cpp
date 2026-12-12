#include "Entrada.h"

bool textoParaInteiro(const char *texto, int &numero) {
    int inicio = 0;
    bool negativo = false;
    if (texto[0] == '-') {
        negativo = true;
        inicio = 1;
    }
    int tamanho = 0;
    while (texto[tamanho] != '\0') {
        tamanho++;
    }
    int qtdDigitos = tamanho - inicio;
    if (qtdDigitos < 1 || qtdDigitos > 9) {
        return false;
    }
    numero = 0;
    for (int i = inicio; i < tamanho; i++) {
        char c = texto[i];
        if (c < '0' || c > '9') {
            return false;
        }
        numero = numero * 10 + (c - '0');
    }
    if (negativo) {
        numero = -numero;
    }
    return true;
}

bool nAceito(int n) {
    return n >= N_MINIMO && n <= N_MAXIMO;
}

bool opcaoMenuAceita(int opcao) {
    return opcao == OPCAO_SAIR || opcao == OPCAO_AUTOMATICO || opcao == OPCAO_JOGAR;
}

// Converte letra maiuscula em minuscula; outros caracteres ficam iguais.
static char minuscula(char c) {
    if (c >= 'A' && c <= 'Z') {
        return (char)(c - 'A' + 'a');
    }
    return c;
}

// Compara sem diferenciar maiusculas de minusculas ('modelo' em minusculas).
static bool igualSemCaixa(const char *texto, const char *modelo) {
    int i = 0;
    while (texto[i] != '\0' && modelo[i] != '\0') {
        if (minuscula(texto[i]) != modelo[i]) {
            return false;
        }
        i++;
    }
    return texto[i] == '\0' && modelo[i] == '\0';
}

bool respostaSimNao(const char *texto, bool &sim) {
    if (igualSemCaixa(texto, "s") || igualSemCaixa(texto, "sim")) {
        sim = true;
        return true;
    }
    if (igualSemCaixa(texto, "n") || igualSemCaixa(texto, "nao")) {
        sim = false;
        return true;
    }
    return false;
}

int interpretarComando(const char *texto, int &peca) {
    if (textoParaInteiro(texto, peca)) {
        return COMANDO_PECA;
    }
    if (igualSemCaixa(texto, "d")) {
        return COMANDO_DICA;
    }
    if (igualSemCaixa(texto, "u")) {
        return COMANDO_DESFAZER;
    }
    if (igualSemCaixa(texto, "r")) {
        return COMANDO_DESISTIR;
    }
    if (igualSemCaixa(texto, "s")) {
        return COMANDO_SALVAR;
    }
    if (igualSemCaixa(texto, "q")) {
        return COMANDO_SAIR;
    }
    return COMANDO_INVALIDO;
}
