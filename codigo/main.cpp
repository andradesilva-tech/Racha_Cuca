// Le N e a imagem, embaralha e mostra o menu. No modo automatico mostra a
// solucao passo a passo; no modo jogar o usuario move as pecas (com dica,
// desfazer e desistir). As imagens dos estados inicial e final sao salvas.
#include "Tabuleiro.h"
#include "Solucionador.h"
#include "Imagem.h"
#include "Entrada.h"
#include "Passos.h"
#include "Jogo.h"
#include "Pilha.h"
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

const char *ARQUIVO_INICIAL = "estado_inicial.ppm";
const char *ARQUIVO_FINAL = "estado_final.ppm";
const char *PASTA_PASSOS = "passos";

// Pergunta N ate receber um valor valido. Devolve -1 se a entrada acabar.
int lerN() {
    string entrada;
    while (true) {
        cout << "Digite o tamanho N do tabuleiro (de " << N_MINIMO
             << " a " << N_MAXIMO << "): ";
        if (!(cin >> entrada)) {
            return -1;
        }
        int n;
        if (!textoParaInteiro(entrada.c_str(), n)) {
            cout << "Entrada invalida: \"" << entrada
                 << "\" nao e um numero inteiro. Tente de novo.\n";
        } else if (!nAceito(n)) {
            cout << "Valor nao aceito: N = " << n << ". O programa aceita N de "
                 << N_MINIMO << " a " << N_MAXIMO << ". Tente de novo.\n";
        } else {
            return n;
        }
    }
}

// Pergunta o caminho da imagem ate conseguir ler uma que caiba N x N pecas.
// Devolve false se a entrada acabar.
bool lerImagem(int n, Imagem &img) {
    string caminho;
    while (true) {
        cout << "Digite o caminho da imagem PPM (formato P3): ";
        if (!getline(cin, caminho)) {
            return false;
        }
        // O "Copiar como caminho" do Windows coloca aspas em volta.
        if (caminho.size() >= 2 && caminho[0] == '"' && caminho[caminho.size() - 1] == '"') {
            caminho = caminho.substr(1, caminho.size() - 2);
        }
        if (caminho.size() == 0) {
            continue;
        }
        if (!lerPPM(caminho.c_str(), img)) {
            cout << "Nao foi possivel ler \"" << caminho << "\". Confira se o arquivo"
                 << " existe e esta no formato PPM texto (P3). Tente de novo.\n";
        } else if (img.largura < n || img.altura < n) {
            cout << "A imagem tem " << img.largura << "x" << img.altura
                 << " pixels: pequena demais para " << n << "x" << n
                 << " pecas. Tente outra.\n";
            liberarImagem(img);
        } else {
            int sobraLargura = img.largura % n;
            int sobraAltura = img.altura % n;
            cout << "Imagem de " << img.largura << "x" << img.altura << " pixels; cada peca tera "
                 << img.largura / n << "x" << img.altura / n << ".\n";
            if (sobraLargura > 0 || sobraAltura > 0) {
                cout << "Aviso: as dimensoes nao sao multiplas de " << n << ". Foram descartados "
                     << sobraLargura << " pixel(s) a direita e " << sobraAltura
                     << " embaixo.\n";
            }
            return true;
        }
    }
}

// Monta a imagem do tabuleiro e grava no arquivo, avisando o resultado.
void salvarEstado(const Imagem pecas[], const Tabuleiro &t, const char *arquivo, const char *nome) {
    Imagem img;
    montarImagem(pecas, t, img);
    if (salvarPPM(arquivo, img)) {
        cout << "Imagem do estado " << nome << " salva em " << arquivo << "\n";
    } else {
        cout << "Nao foi possivel salvar " << arquivo << "\n";
    }
    liberarImagem(img);
}

int movimentosDeEmbaralhamento(int n) {
    if (n == 2) {
        return 15;
    }
    if (n == 3) {
        return 40;
    }
    return 200;
}

// Mostra o menu ate receber uma opcao valida. Devolve -1 se a entrada acabar.
int lerOpcaoMenu() {
    string entrada;
    while (true) {
        cout << "\nO que deseja fazer?\n";
        cout << "  1 - Resolver automaticamente\n";
        cout << "  2 - Jogar (voce move as pecas)\n";
        cout << "  0 - Sair\n";
        cout << "Opcao: ";
        if (!(cin >> entrada)) {
            return -1;
        }
        int opcao;
        if (!textoParaInteiro(entrada.c_str(), opcao)) {
            cout << "Entrada invalida: \"" << entrada
                 << "\" nao e um numero inteiro. Tente de novo.\n";
        } else if (!opcaoMenuAceita(opcao)) {
            cout << "Opcao nao existe: " << opcao << ". Escolha uma das opcoes do menu.\n";
        } else {
            return opcao;
        }
    }
}

// Faz a pergunta ate receber s ou n. Devolve false se a entrada acabar.
bool lerSimNao(const char *pergunta, bool &sim) {
    string entrada;
    while (true) {
        cout << pergunta;
        if (!(cin >> entrada)) {
            return false;
        }
        if (respostaSimNao(entrada.c_str(), sim)) {
            return true;
        }
        cout << "Resposta invalida: \"" << entrada << "\". Digite s ou n.\n";
    }
}

// Pergunta se o usuario quer uma imagem por passo, avisa quantos arquivos
// serao gerados (pede confirmacao se forem muitos) e prepara a pasta.
// Devolve true se as imagens devem ser salvas.
bool perguntarSalvarPassos(const Imagem pecas[], int n, int arquivos) {
    bool sim;
    if (!lerSimNao("Deseja salvar uma imagem PPM por passo? (s/n): ", sim) || !sim) {
        return false;
    }
    double bytes = tamanhoAproximadoPPM(pecas[0].largura * n, pecas[0].altura * n) * arquivos;
    double mb = (int)(bytes / 100000.0 + 0.5) / 10.0;     // MB com uma casa decimal
    cout << "Serao gerados " << arquivos << " arquivos em " << PASTA_PASSOS
         << "/ (cerca de " << mb << " MB no total).\n";
    if (arquivos > AVISO_MUITOS_ARQUIVOS) {
        cout << "Atencao: sao mais de " << AVISO_MUITOS_ARQUIVOS
             << " arquivos, e PPM em texto ocupa bastante espaco.\n";
        if (!lerSimNao("Confirma a gravacao? (s/n): ", sim) || !sim) {
            cout << "As imagens dos passos nao serao salvas.\n";
            return false;
        }
    }
    if (!prepararPasta(PASTA_PASSOS)) {
        cout << "Nao foi possivel criar ou gravar na pasta \"" << PASTA_PASSOS << "\".\n"
             << "Crie a pasta manualmente onde o programa esta rodando (comando: mkdir "
             << PASTA_PASSOS << ") e rode de novo. Os passos serao mostrados so no terminal.\n";
        return false;
    }
    return true;
}

// Resolve o tabuleiro a partir do estado atual, mostra cada passo no
// terminal (e, se o usuario quiser, grava uma imagem por passo) e salva a
// imagem do estado final. Devolve false se nao achar a solucao.
bool mostrarSolucao(const Imagem pecas[], Tabuleiro &t) {
    cout << "\nResolvendo...\n";
    Solucao s;
    criarSolucao(s);
    int estrategia = resolver(t, s);
    if (estrategia == ESTRATEGIA_NENHUMA) {
        cout << "Nao foi possivel encontrar a solucao.\n";
        liberarSolucao(s);
        return false;
    }
    cout << "Solucao encontrada com " << s.quantidade << " movimentos, usando "
         << nomeEstrategia(estrategia) << ".\n";

    // Um arquivo por passo, mais o passo 0 (estado antes do primeiro movimento).
    bool salvarPassos = perguntarSalvarPassos(pecas, t.n, s.quantidade + 1);
    int salvos = 0;
    if (salvarPassos && salvarImagemPasso(pecas, t, PASTA_PASSOS, 0, s.quantidade)) {
        salvos++;
    }

    for (int i = 0; i < s.quantidade; i++) {
        aplicarMovimento(t, s.movimentos[i]);
        cout << "\nPasso " << (i + 1) << " de " << s.quantidade
             << ": mover a peca " << s.movimentos[i] << "\n";
        imprimirTabuleiro(t);
        if (salvarPassos && salvarImagemPasso(pecas, t, PASTA_PASSOS, i + 1, s.quantidade)) {
            salvos++;
        }
    }

    if (estaResolvido(t)) {
        cout << "\nTabuleiro resolvido!\n";
    }
    if (salvarPassos) {
        char primeiro[TAMANHO_NOME_ARQUIVO];
        char ultimo[TAMANHO_NOME_ARQUIVO];
        nomeArquivoPasso(PASTA_PASSOS, 0, s.quantidade, primeiro, TAMANHO_NOME_ARQUIVO);
        nomeArquivoPasso(PASTA_PASSOS, s.quantidade, s.quantidade, ultimo, TAMANHO_NOME_ARQUIVO);
        cout << salvos << " de " << (s.quantidade + 1) << " imagens dos passos salvas ("
             << primeiro << " ate " << ultimo << ").\n";
    }
    salvarEstado(pecas, t, ARQUIVO_FINAL, "final");
    liberarSolucao(s);
    return true;
}

// Escreve as pecas que podem ir para o vazio, ex.: "3, 5 ou 8".
void imprimirOpcoes(const Tabuleiro &t) {
    int mov[4];
    int qtd = movimentosValidos(t, mov);
    for (int i = 0; i < qtd; i++) {
        if (i == qtd - 1 && i > 0) {
            cout << " ou ";
        } else if (i > 0) {
            cout << ", ";
        }
        cout << mov[i];
    }
}

// Salva a imagem do estado atual do jogo em jogo_mov_NNN.ppm (NNN = movimentos).
void salvarJogoAtual(const Imagem pecas[], const Tabuleiro &t, int movimentos) {
    char nome[TAMANHO_NOME_ARQUIVO];
    montarNomeArquivo("", "jogo_mov_", movimentos, movimentos, nome, TAMANHO_NOME_ARQUIVO);
    salvarEstado(pecas, t, nome, "atual");
}

// Parabeniza e compara os movimentos do usuario com os da solucao automatica.
void mostrarVitoria(const Tabuleiro &t, int movimentos, int desfeitos, int dicas,
                    int estrategia, int movimentosAutomatica) {
    cout << "\nParabens! Voce resolveu o quebra-cabeca!\n";
    imprimirTabuleiro(t);
    cout << "Total de movimentos: " << movimentos;
    if (desfeitos > 0) {
        cout << " (e " << desfeitos << " desfeito(s))";
    }
    if (dicas > 0) {
        cout << "; dicas usadas: " << dicas;
    }
    cout << ".\n";

    if (estrategia == ESTRATEGIA_NENHUMA) {
        return;
    }
    cout << "A solucao automatica (" << nomeEstrategia(estrategia) << ") usou "
         << movimentosAutomatica << " movimentos";
    if (estrategia == ESTRATEGIA_BFS) {
        cout << ", que e o minimo possivel.\n";
    } else {
        cout << " (essa estrategia nao garante o minimo).\n";
    }
    if (movimentos < movimentosAutomatica) {
        cout << "Voce usou " << (movimentosAutomatica - movimentos)
             << " movimento(s) a menos que o programa!\n";
    } else if (movimentos == movimentosAutomatica) {
        cout << "Voce empatou com o programa!\n";
    } else {
        cout << "Voce usou " << (movimentos - movimentosAutomatica)
             << " movimento(s) a mais que o programa.\n";
    }
}

// O usuario move as pecas. O historico de movimentos fica numa Pilha, para
// o desfazer. Devolve false se a solucao pedida com 'r' nao for encontrada.
bool modoJogar(const Imagem pecas[], Tabuleiro &t) {
    // Solucao automatica do mesmo embaralhamento, para comparar no final.
    Solucao referencia;
    criarSolucao(referencia);
    int estrategia = resolver(t, referencia);
    int movimentosAutomatica = referencia.quantidade;
    liberarSolucao(referencia);

    Pilha historico;
    criarPilha(historico);
    int desfeitos = 0;
    int dicas = 0;
    bool jogando = true;
    bool resultado = true;

    cout << "\nModo jogar: digite o numero da peca que quer mover para o espaco vazio.\n"
         << "Comandos: d = dica, u = desfazer, r = desistir (o programa resolve),\n"
         << "          s = salvar imagem do estado atual, q = sair\n";

    while (jogando && !estaResolvido(t)) {
        cout << "\nMovimentos: " << historico.tamanho << "\n";
        imprimirTabuleiro(t);
        cout << "Peca ou comando: ";
        string entrada;
        if (!(cin >> entrada)) {
            cout << "\nEntrada encerrada. Saindo do jogo.\n";
            jogando = false;
        } else {
            int peca = 0;
            int comando = interpretarComando(entrada.c_str(), peca);
            if (comando == COMANDO_PECA) {
                if (!pecaExiste(t, peca)) {
                    cout << "Nao existe a peca " << peca << ": as pecas vao de 1 a "
                         << t.n * t.n - 1 << ".\n";
                } else if (!jogarPeca(t, historico, peca)) {
                    cout << "A peca " << peca << " nao esta ao lado do espaco vazio. Pode mover: ";
                    imprimirOpcoes(t);
                    cout << ".\n";
                }
            } else if (comando == COMANDO_DICA) {
                dicas++;
                int dica = proximoMovimento(t);
                if (dica > 0) {
                    cout << "Dica: mova a peca " << dica << ".\n";
                } else {
                    cout << "Nao foi possivel calcular uma dica.\n";
                }
            } else if (comando == COMANDO_DESFAZER) {
                if (desfazerMovimento(t, historico)) {
                    desfeitos++;
                    cout << "Ultimo movimento desfeito.\n";
                } else {
                    cout << "Nao ha movimento para desfazer.\n";
                }
            } else if (comando == COMANDO_DESISTIR) {
                cout << "Voce parou com " << historico.tamanho
                     << " movimentos. O programa resolve a partir daqui.\n";
                resultado = mostrarSolucao(pecas, t);
                jogando = false;
            } else if (comando == COMANDO_SALVAR) {
                salvarJogoAtual(pecas, t, historico.tamanho);
            } else if (comando == COMANDO_SAIR) {
                cout << "Saindo do jogo com " << historico.tamanho << " movimentos.\n";
                jogando = false;
            } else {
                cout << "Comando invalido: \"" << entrada
                     << "\". Digite o numero de uma peca ou d, u, r, s, q.\n";
            }
        }
    }

    // So chega resolvido com 'jogando' ainda true se foi o usuario que resolveu.
    if (jogando && estaResolvido(t)) {
        mostrarVitoria(t, historico.tamanho, desfeitos, dicas, estrategia, movimentosAutomatica);
        salvarEstado(pecas, t, ARQUIVO_FINAL, "final");
    }
    liberarPilha(historico);
    return resultado;
}

int main() {
    srand(time(0));

    int n = lerN();
    if (n == -1) {
        cout << "\nNenhum valor valido foi informado. Encerrando.\n";
        return 1;
    }
    cin.ignore(10000, '\n');     // descarta o resto da linha do N antes do getline

    Imagem original;
    if (!lerImagem(n, original)) {
        cout << "\nNenhuma imagem valida foi informada. Encerrando.\n";
        return 1;
    }
    Imagem *pecas = recortarPecas(original, n);
    liberarImagem(original);

    Tabuleiro t;
    criarTabuleiro(t, n);
    embaralhar(t, movimentosDeEmbaralhamento(n));

    cout << "\nTabuleiro embaralhado (" << n << "x" << n << "):\n";
    imprimirTabuleiro(t);
    salvarEstado(pecas, t, ARQUIVO_INICIAL, "inicial");

    int retorno = 0;
    int opcao = lerOpcaoMenu();
    if (opcao == -1) {
        cout << "\nNenhuma opcao foi informada. Encerrando.\n";
        retorno = 1;
    } else if (opcao == OPCAO_AUTOMATICO) {
        if (!mostrarSolucao(pecas, t)) {
            retorno = 1;
        }
    } else if (opcao == OPCAO_JOGAR) {
        if (!modoJogar(pecas, t)) {
            retorno = 1;
        }
    } else {
        cout << "Ate a proxima!\n";
    }

    destruirTabuleiro(t);
    liberarPecas(pecas, n);
    return retorno;
}
