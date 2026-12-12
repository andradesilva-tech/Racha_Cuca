# Simulador Racha Cuca — SIN 216

Simulador do quebra-cabeça deslizante (Racha Cuca). O programa carrega uma
imagem, divide em N×N peças, remove o canto inferior direito e embaralha.
Depois, num menu, você escolhe entre **resolver automaticamente** (o programa
mostra os passos no terminal e, se você quiser, grava uma imagem por passo)
ou **jogar** (você move as peças, com dica, desfazer e desistir). As imagens
dos estados inicial e final são salvas em arquivo.

## Autor

João Marcos Andrade e Silva — Matrícula: `9945`
Gabriel de Sousa Siqueira - Matrícula: `9946`

## Requisitos e dependências

- Compilador C++ com suporte a C++14 (testado com **g++ 6.3.0** do MinGW)
- **CMake** 3.10 ou superior
- **Ninja** (gerador de build) — necessário no MinGW quando o caminho do
  projeto contém espaços, pois o `mingw32-make` antigo falha nesse caso
- Sistema operacional: Windows (desenvolvido no Windows 11)
- Para **ver** as imagens `.ppm`: GIMP, IrfanView ou uma extensão de
  visualização PPM no VS Code (o Visualizador de Fotos do Windows não abre PPM)

Nenhuma biblioteca externa é usada. Só a biblioteca padrão do C++
(`iostream`, `fstream`, `string`, `cstdlib`, `ctime`, `cstdio`); as estruturas
de dados são todas implementadas no próprio projeto. Para criar a pasta
`passos/` é usada a função do próprio sistema: `_mkdir` (`<direct.h>`) no
Windows e `mkdir` (`<sys/stat.h>`) no Linux, escolhida com `#ifdef _WIN32`.

O build liga os avisos `-Wall -Wextra`, e o código compila sem nenhum aviso.

## Como compilar

### Opção A — CMake + Ninja (recomendada)

```sh
cmake -S codigo -B build -G Ninja
cmake --build build
```

O executável `racha_cuca` e os executáveis de teste são gerados em `build/`.

> Em um caminho **sem espaços** também funciona o gerador padrão
> (`cmake -S codigo -B build -G "MinGW Makefiles"`). Com espaços no caminho,
> use Ninja.

### Opção B — g++ direto (sem CMake)

```sh
mkdir build
cd codigo
g++ -std=c++14 -O2 -Wall -Wextra -o ../build/racha_cuca main.cpp Tabuleiro.cpp Fila.cpp Pilha.cpp TabelaHash.cpp Solucionador.cpp Imagem.cpp Entrada.cpp Passos.cpp Jogo.cpp
```

### Opção C — Linux do WSL (quando o Windows bloqueia o executável)

Se o **Smart App Control** do Windows 11 estiver ligado, ele bloqueia
executáveis recém-compilados (aparece "Uma política de Controle de Aplicativo
bloqueou este arquivo" ou, no ctest, `Not Run` / `BAD_COMMAND`). Não é falha
do código. Programas Linux rodando no WSL não passam por esse bloqueio:

```sh
# uma vez só, no PowerShell: instala o compilador no Ubuntu do WSL
wsl -d Ubuntu -u root -- apt-get install -y g++ cmake ninja-build

# compilar, testar e rodar (o build Linux fica em build/linux)
wsl -d Ubuntu
cd "/mnt/c/Users/João Marcos/Documents/Racha_Cuca"
cmake -S codigo -B build/linux -G Ninja
cmake --build build/linux
ctest --test-dir build/linux --output-on-failure
cd build/linux && ./racha_cuca        # imagem: ../../imagens/exemplo.ppm
```

A outra saída é desligar o Smart App Control em *Segurança do Windows →
Controle de aplicativos e navegador*. Atenção: em muitas versões do Windows 11,
depois de desligado ele só volta reinstalando o sistema.

## Como executar

Rode de dentro da pasta `build/`, para os caminhos relativos das imagens funcionarem:

```sh
cd build
./racha_cuca
```

O programa pergunta:

1. o tamanho **N** (de 2 a 6). Texto, número com vírgula ou ponto e valores
   fora de 2 a 6 são recusados com uma mensagem, e o programa pergunta de novo;
2. o **caminho da imagem** PPM, por exemplo `../imagens/exemplo.ppm`. Se o
   arquivo não existir ou não for PPM texto (P3), o programa avisa e pergunta
   de novo. Caminhos entre aspas também são aceitos.

Depois ele recorta a imagem em N×N peças, retira a do canto inferior direito,
**embaralha** o tabuleiro com movimentos aleatórios válidos (por isso a
configuração sempre tem solução), salva `estado_inicial.ppm` e mostra o menu:

```
O que deseja fazer?
  1 - Resolver automaticamente
  2 - Jogar (voce move as pecas)
  0 - Sair
```

A opção é validada como o N: texto ou número fora do menu são recusados e o
menu aparece de novo.

Os arquivos `estado_inicial.ppm` e `estado_final.ppm` ficam na pasta onde o
programa foi executado. O espaço vazio aparece preto nas imagens.

### 1 — Resolver automaticamente

O programa **resolve**, escolhendo a estratégia pelo tamanho, e pergunta se
você quer **salvar uma imagem por passo** (`s`/`n`). Depois mostra a
**solução passo a passo** no terminal (qual peça mover e como fica o
tabuleiro) e salva `estado_final.ppm`.

**Imagens dos passos:** se a resposta for `s`, cada estado é gravado na pasta
`passos/`, criada automaticamente onde o programa roda:
`passos/passo_000.ppm` (o tabuleiro embaralhado), `passo_001.ppm`, ...
Antes de gravar, o programa avisa quantos arquivos serão gerados e o tamanho
aproximado. Se forem **mais de 100**, ele pede confirmação, porque PPM em texto
ocupa bastante espaço (o 5×5 com a imagem de 120×120 gera uns 170 arquivos,
cerca de 30 MB). Se a solução tiver mais de 999 passos, os nomes ganham um
dígito a mais (`passo_0000.ppm`), para continuarem em ordem. Se a pasta não
puder ser criada, o programa explica como criá-la (`mkdir passos`) e mostra
os passos só no terminal. Arquivos de uma execução anterior com o mesmo nome
são substituídos.

Exemplo (N = 3, imagem com sobra):

```
Digite o tamanho N do tabuleiro (de 2 a 6): 3
Digite o caminho da imagem PPM (formato P3): ../imagens/exemplo_sobra.ppm
Imagem de 125x97 pixels; cada peca tera 41x32.
Aviso: as dimensoes nao sao multiplas de 3. Foram descartados 2 pixel(s) a direita e 1 embaixo.

Tabuleiro embaralhado (3x3):
8	3	 	
6	1	5	
7	4	2	
Imagem do estado inicial salva em estado_inicial.ppm

O que deseja fazer?
  1 - Resolver automaticamente
  2 - Jogar (voce move as pecas)
  0 - Sair
Opcao: 1

Resolvendo...
Solucao encontrada com 24 movimentos, usando busca em largura (BFS).
Deseja salvar uma imagem PPM por passo? (s/n): s
Serao gerados 25 arquivos em passos/ (cerca de 3.6 MB no total).
...
Passo 24 de 24: mover a peca 6
1	2	3	
4	5	6	
7	8	 	

Tabuleiro resolvido!
25 de 25 imagens dos passos salvas (passos/passo_000.ppm ate passos/passo_024.ppm).
Imagem do estado final salva em estado_final.ppm
```

### 2 — Jogar

O programa mostra o tabuleiro e o **contador de movimentos** e pede o número
da peça que você quer mover para o espaço vazio. Se a peça não estiver ao
lado do vazio, ele explica o erro, diz quais peças podem mover e pergunta de
novo, sem encerrar. Além do número da peça, valem os comandos (maiúsculas
também):

| Comando | O que faz |
|---|---|
| `d` | **dica**: roda o solucionador a partir do estado atual e mostra só o próximo movimento |
| `u` | **desfazer** o último movimento (o histórico fica numa **Pilha**; dá para desfazer até o início) |
| `r` | **desistir**: o programa resolve a partir do estado atual e mostra o passo a passo (como na opção 1, inclusive a pergunta das imagens) |
| `s` | **salvar** a imagem do estado atual em `jogo_mov_NNN.ppm` (NNN = movimentos feitos) |
| `q` | sair do jogo |

Quando o tabuleiro fica resolvido, o programa dá os parabéns, mostra o total
de movimentos (e quantos foram desfeitos e quantas dicas foram usadas),
compara com a solução automática do mesmo embaralhamento e salva
`estado_final.ppm`.

```
Movimentos: 3
1	2	3	
4	5	 	
7	8	6	
Peca ou comando: 2
A peca 2 nao esta ao lado do espaco vazio. Pode mover: 3, 6 ou 5.
...
Peca ou comando: 6

Parabens! Voce resolveu o quebra-cabeca!
...
Total de movimentos: 20; dicas usadas: 2.
A solucao automatica (busca em largura (BFS)) usou 20 movimentos, que e o minimo possivel.
Voce empatou com o programa!
Imagem do estado final salva em estado_final.ppm
```

No 2×2 e no 3×3 a dica vem da BFS, então seguir só as dicas resolve com o
**mínimo** de movimentos. Do 4×4 em diante a dica vem das camadas, que
recalculam o plano a cada pedido. Por isso, seguir só as dicas pode dar mais
movimentos que a solução automática (num teste no 4×4: 98 contra 76).

### Estratégias de solução

| N | Estratégia | Estruturas usadas | Solução mínima? |
|---|---|---|---|
| 2 e 3 | Busca em largura (BFS) completa | Fila, Tabela Hash, Pilha | sim |
| 4, 5 e 6 | Estratégia por camadas | BFS reduzida (Fila, Tabela Hash, Pilha) | não |

Toda a solução é feita com **busca em largura**. No 2×2 e no 3×3, a BFS
percorre o espaço de estados inteiro (o 3×3 tem 181.440 estados alcançáveis).
A partir do 4×4 isso não cabe na memória (o 4×4 tem cerca de 10 trilhões de
estados), então o tabuleiro é resolvido por partes: a linha de cima e a coluna
da esquerda são arrumadas e travadas, e o processo se repete no tabuleiro
menor que sobra. Cada encaixe é uma BFS pequena, que só acompanha o vazio e as
peças que estão sendo encaixadas.

## Imagens

O programa lê imagens **PPM texto (P3)**. A pasta `imagens/` tem duas imagens
de teste, geradas para o projeto (degradê de cores com um círculo no meio):

| Arquivo | Tamanho | Para que serve |
|---|---|---|
| `imagens/exemplo.ppm` | 120×120 | divide exatamente por N = 2, 3, 4, 5 e 6 |
| `imagens/exemplo_sobra.ppm` | 125×97 | não é múltipla de nenhum N: mostra o tratamento da sobra |

**Dimensões não múltiplas de N:** cada peça tem `largura/N × altura/N`
(divisão inteira) e os pixels que sobram na borda direita e na de baixo são
descartados. O programa avisa quantos pixels foram descartados.

**Para usar outra imagem:** abra a foto no GIMP, use *Arquivo → Exportar como*,
escolha o nome terminado em `.ppm` e, na janela seguinte, marque **ASCII**.

## Como rodar os testes

```sh
ctest --test-dir build --output-on-failure
```

No WSL (veja a Opção C): `ctest --test-dir build/linux --output-on-failure`.

São 10 executáveis de teste:

| Teste (ctest) | Arquivo | O que confere |
|---|---|---|
| `tabuleiro` | `testes.cpp` | movimentos no centro, nas bordas e nos cantos; movimento inválido não muda nada; embaralhar (cada peça uma vez, um único vazio, nunca resolvido) |
| `fila` | `testes_fila.cpp` | ordem FIFO, fila vazia, muitos elementos |
| `pilha` | `testes_pilha.cpp` | ordem LIFO, inversão de sequência, pilha vazia |
| `tabela_hash` | `testes_hash.cpp` | inserção/busca, chave repetida, colisões, chaves enormes |
| `solucionador` | `testes_solucionador.cpp` | BFS (N=2,3) e camadas (N=3 a 6): todo movimento válido e tabuleiro resolvido no fim; a BFS nunca é mais longa que o embaralhamento nem que as camadas; `resolver` escolhe a estratégia certa para cada N |
| `imagem` | `testes_imagem.cpp` | ler/salvar PPM, comentários, arquivo inexistente ou inválido, recorte com e sem sobra, montagem |
| `entrada` | `testes_entrada.cpp` | textos que não são número (`abc`, `3.5`, vazio...), N não aceito (1, 0, 7, negativo...), opções do menu, respostas `s`/`n` e comandos do modo jogar |
| `integracao` | `testes_integracao.cpp` | fluxo completo para N = 2 a 6 com imagem 125×97 (com sobra): na imagem inicial cada peça, menos a retirada, aparece uma única vez e há um só vazio; todos os movimentos exibidos são válidos; a imagem final é a original reconstruída |
| `jogo` | `testes_jogo.cpp` | desfazer com a Pilha volta **exatamente** ao estado anterior (peças e vazio), também numa sequência de 25 movimentos para N = 2 a 6; desfazer sem histórico e movimento inválido não mudam nada; a dica é um movimento válido e, no 2×2 e no 3×3, deixa a solução mínima 1 movimento mais curta; seguindo só as dicas o 3×3 fica resolvido no mínimo; dica válida também no 4×4 a 6×6 |
| `passos` | `testes_passos.cpp` | nomes `passos/passo_000.ppm`, `passo_007`, `passo_123`; mais dígitos com mais de 999 passos; sem pasta; nome que não cabe; nomes em ordem; criação da pasta |

Cada executável devolve código de saída `0` quando todos os testes passam.

> **Windows 11 com Smart App Control ligado:** o Windows pode bloquear os
> executáveis recém-compilados e o `ctest` mostra `Not Run` / `BAD_COMMAND`.
> Não é falha do código: use a Opção C (WSL) da seção "Como compilar".

## Estrutura do projeto

```
codigo/
  Tabuleiro.{h,cpp}      estado, movimentos válidos, aplicar movimento,
                         verificar solução, imprimir, embaralhar (não conhece imagem)
  Fila.{h,cpp}           fila dinâmica (encadeada) de inteiros
  Pilha.{h,cpp}          pilha dinâmica (encadeada) de inteiros
  TabelaHash.{h,cpp}     tabela hash (método da divisão, colisões por encadeamento)
  Solucionador.{h,cpp}   BFS completa e estratégia por camadas (feita de BFS pequenas)
  Imagem.{h,cpp}         ler/salvar PPM, recortar em N×N, montar a imagem de um tabuleiro
  Entrada.{h,cpp}        validação do texto digitado: N, opção do menu, s/n, comandos do jogo
  Passos.{h,cpp}         nomes passos/passo_NNN.ppm, criação da pasta, imagem de cada passo
  Jogo.{h,cpp}           modo jogar: mover com histórico (Pilha), desfazer, dica
  main.cpp               leitura das entradas, menu, modo automático, modo jogar
  testes*.cpp            executáveis de teste
  CMakeLists.txt         configuração de build
imagens/                 imagens de teste
relatorio/               relatório em PDF
```

## Limitações conhecidas

- Só lê **PPM texto (P3)**. PNG, JPG e PPM binário (P6) precisam ser
  convertidos antes (veja a seção Imagens). O tamanho máximo aceito é 4000×4000.
- Caminhos de arquivo com acento podem falhar no terminal do Windows por
  causa da codificação de caracteres; prefira caminhos relativos, como
  `../imagens/exemplo.ppm`.
- A **estratégia por camadas** (N = 4, 5 e 6) é rápida, mas não garante o
  menor número de movimentos: no 4×4, por exemplo, as soluções ficam entre
  70 e 110 movimentos, enquanto a mínima costuma ficar entre 30 e 40.
- No modo jogar do 4×4 em diante, cada dica recalcula as camadas a partir do
  estado atual; seguir só as dicas resolve, mas pode usar mais movimentos que
  a solução automática.
- As imagens dos passos em PPM texto ocupam bastante espaço (cerca de 12 bytes
  por pixel em cada arquivo); por isso o aviso acima de 100 arquivos.

## Materiais consultados

### C++ e estruturas de dados

- [cppreference — expressão `new`](https://en.cppreference.com/w/cpp/language/new):
  alocação dinâmica (vetor de peças, pixels da imagem).
- [LearnCpp — arrays alocados dinamicamente](https://www.learncpp.com/cpp-tutorial/dynamically-allocating-arrays/):
  `new[]` e `delete[]` com tamanho definido durante a execução.
- Contêineres da biblioteca padrão, consultados **só para comparar** com as
  estruturas implementadas à mão no projeto (o código não os usa):
  [`std::vector`](https://en.cppreference.com/w/cpp/container/vector),
  [`std::queue`](https://en.cppreference.com/w/cpp/container/queue) (Fila / FIFO),
  [`std::stack`](https://en.cppreference.com/w/cpp/container/stack) (Pilha / LIFO),
  [`std::list`](https://en.cppreference.com/w/cpp/container/list) (lista duplamente encadeada),
  [`std::unordered_set`](https://en.cppreference.com/w/cpp/container/unordered_set) (tabela hash de estados visitados).

### O quebra-cabeça

- [RMIT Learning Lab — N-Puzzle](https://learninglab.rmit.edu.au/Toolbox/AI-Search/2015/index.html):
  visualização interativa de BFS, A* e heurísticas (incluindo Manhattan) no 8-puzzle.
- [Wolfram MathWorld — 15 Puzzle](https://mathworld.wolfram.com/15Puzzle.html):
  história e critério de solubilidade por paridade.
- [Wikipedia — 15 puzzle](https://en.wikipedia.org/wiki/15_puzzle):
  regras, paridade e dificuldade de achar a solução mínima.

### Busca em largura (BFS)

- [MIT 6.006 (2020) — Recitation 9: grafos e BFS](https://ocw.mit.edu/courses/6-006-introduction-to-algorithms-spring-2020/6afd7e9a85d7d36e204533569f9fccf6_MIT6_006S20_r09.pdf):
  busca por níveis e caminho mais curto em número de arestas.
- [MIT 6.006 — aula em vídeo "9. Breadth-First Search"](https://www.youtube.com/watch?v=oFVYVzlvk9c).

### A* e heurísticas

- [Stanford — A*](https://cs.stanford.edu/people/eroberts/courses/soco/projects/intelligent-search/astar.html):
  f = g + h, listas aberta e fechada, admissibilidade.
- [Stanford CS 221 — resumo de modelos baseados em estados](https://stanford.edu/~shervine/teaching/cs-221/cheatsheet-states-models/):
  BFS, custo uniforme, A* e heurísticas.
- [MIT 16.410 — notas sobre busca](https://web.mit.edu/16.410/www/lectures_fall04/l6_informed-search-notes.pdf):
  busca de custo uniforme, Dijkstra e busca informada.

### Formato de imagem

- [Netpbm — especificação do formato PPM](https://netpbm.sourceforge.net/doc/ppm.html):
  cabeçalho (`P3`/`P6`, largura, altura, maxval) e pixels RGB.
