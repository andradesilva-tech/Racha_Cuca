// Validacao do que o usuario digita (separada do main para poder ser testada).
#ifndef ENTRADA_H
#define ENTRADA_H

const int N_MINIMO = 2;
const int N_MAXIMO = 6;

// Converte texto em inteiro. Devolve false se tiver algo que nao seja digito
// (ex.: "abc", "3.5", "4x", "") ou se tiver mais de 9 digitos.
bool textoParaInteiro(const char *texto, int &numero);

// true se o programa aceita esse tamanho de tabuleiro.
bool nAceito(int n);

// Opcoes do menu inicial.
const int OPCAO_SAIR = 0;
const int OPCAO_AUTOMATICO = 1;
const int OPCAO_JOGAR = 2;

// true se a opcao existe no menu.
bool opcaoMenuAceita(int opcao);

// Le uma resposta de sim ou nao: "s", "sim", "n", "nao" (maiusculas ou
// minusculas). Devolve false se o texto nao for nenhuma delas.
bool respostaSimNao(const char *texto, bool &sim);

// Comandos do modo jogar.
const int COMANDO_INVALIDO = -1;
const int COMANDO_PECA = 0;       // um numero: a peca que o usuario quer mover
const int COMANDO_DICA = 1;       // d
const int COMANDO_DESFAZER = 2;   // u
const int COMANDO_DESISTIR = 3;   // r
const int COMANDO_SALVAR = 4;     // s
const int COMANDO_SAIR = 5;       // q

// Descobre qual comando foi digitado (letras maiusculas tambem valem).
// Se for um numero, devolve COMANDO_PECA e coloca o numero em 'peca'.
int interpretarComando(const char *texto, int &peca);

#endif
