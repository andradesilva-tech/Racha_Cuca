// Gravacao de uma imagem PPM por passo da solucao (passos/passo_000.ppm,
// passos/passo_001.ppm, ...). O passo 0 e o tabuleiro embaralhado.
#ifndef PASSOS_H
#define PASSOS_H

#include "Imagem.h"
#include "Tabuleiro.h"

const int TAMANHO_NOME_ARQUIVO = 260;   // limite de caminho do Windows
const int AVISO_MUITOS_ARQUIVOS = 100;  // acima disso o programa pede confirmacao

// Quantos digitos tem o numero (0 tem 1 digito).
int quantidadeDigitos(int numero);

// Monta "<pasta>/<prefixo><numero com zeros>.ppm" em 'saida'. O numero ganha
// zeros a esquerda ate ter os mesmos digitos de 'maior' (no minimo 3), para
// os arquivos ficarem em ordem quando listados. Se 'pasta' for "" nao poe a
// barra. Devolve false se o nome nao couber em 'tamanhoSaida'.
//   montarNomeArquivo("passos", "passo_", 7, 24, ...)  ->  passos/passo_007.ppm
bool montarNomeArquivo(const char *pasta, const char *prefixo, int numero, int maior,
                       char saida[], int tamanhoSaida);

// Atalho para o nome do arquivo de um passo: <pasta>/passo_NNN.ppm.
bool nomeArquivoPasso(const char *pasta, int numero, int totalPassos,
                      char saida[], int tamanhoSaida);

// Cria a pasta, se ainda nao existir, e confere se da para gravar nela.
// Devolve false se nao for possivel usar a pasta.
bool prepararPasta(const char *pasta);

// Tamanho aproximado, em bytes, de um arquivo PPM texto com essa imagem
// (cada pixel ocupa uns 12 caracteres: "255 255 255\n").
double tamanhoAproximadoPPM(int largura, int altura);

// Monta a imagem do tabuleiro e grava como o passo 'numero'.
bool salvarImagemPasso(const Imagem pecas[], const Tabuleiro &t, const char *pasta,
                       int numero, int totalPassos);

#endif
