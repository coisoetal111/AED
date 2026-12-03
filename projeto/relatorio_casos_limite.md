# Relatório de casos-limite — HealkrISTin (fase 1 + fase final)


## A. dados válidos / limites

| # | Caso | Veredicto | Detalhe |
|---|---|---|---|
| 1 | 1 cidade, sem ligações, Task1-4 | ✅ OK | 0.00s |
| 2 | tudo ligado -> Task3/4 dão -2 | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37243==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x72b4637e0080 at pc 0x62968d9b1ba5 bp 0x7ffe5a86dcb0 sp 0x7ffe5a86dca0 |
| 3 | nenhuma ligação (todos isolados) | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37245==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x79ad04de00b8 at pc 0x62d77b43fba5 bp 0x7ffcce8128c0 sp 0x7ffcce8128b0 |
| 4 | cidade 0 / negativa / C+1 (fora do mapa) | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37247==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x76d97b3e00e0 at pc 0x5f859d52aba5 bp 0x7ffecb4bb1b0 sp 0x7ffecb4bb1a0 |
| 5 | ligações duplicadas, invertidas e auto-laços | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37249==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x7931569e00e8 at pc 0x63e8e53e4ba5 bp 0x7ffd36565740 sp 0x7ffd36565730 |
| 6 | mesmo Task3 repetido para cidades diferentes | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37251==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x784247fe00f0 at pc 0x5657b4335ba5 bp 0x7ffe4c8650e0 sp 0x7ffe4c8650d0 |
| 7 | empate de distância -> menor número de cidade (Task3) | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37253==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x7bd54a9e0080 at pc 0x560d48c8eba5 bp 0x7ffe47a45e50 sp 0x7ffe47a45e40 |
| 8 | empate de distância em Task4 | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37255==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x79c1c09e00e8 at pc 0x5cd7ca118ba5 bp 0x7fff89498e00 sp 0x7fff89498df0 |
| 9 | Task4 != Task3 (exemplo do enunciado) | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37257==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x6ce560de00e0 at pc 0x57aa8eb54ba5 bp 0x7ffc57600e90 sp 0x7ffc57600e80 |
| 10 | coordenadas 60000 (overflow int nas distâncias) | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37259==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x71f3871e0080 at pc 0x5d8de3208ba5 bp 0x7ffc649da1c0 sp 0x7ffc649da1b0 |
| 11 | coordenadas até 2e9 (long long necessário) | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37261==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x6e54067e0080 at pc 0x5e4e409ddba5 bp 0x7ffd169e2990 sp 0x7ffd169e2980 |
| 12 | ficheiro .quests vazio | ✅ OK | 0.01s |
| 13 | L=0 com cabeçalho só | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37264==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x6ca1d2be00b0 at pc 0x5a9c7bb1bba5 bp 0x7ffe15d62910 sp 0x7ffe15d62900 |
| 14 | L maior que nº de linhas reais | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37266==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x76d7e89e00e0 at pc 0x5ce495e51ba5 bp 0x7fffec550740 sp 0x7fffec550730 |
| 15 | L menor que nº de linhas reais (linhas extra) | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37268==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x73c0efbe00e0 at pc 0x5c29785e2ba5 bp 0x7ffe3a8b3c90 sp 0x7ffe3a8b3c80 |

## B. formato do .quests

| # | Caso | Veredicto | Detalhe |
|---|---|---|---|
| 1 | fim de linha CRLF (Windows) | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37276==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x6e7001be00e8 at pc 0x623611323ba5 bp 0x7ffeedaa8c10 sp 0x7ffeedaa8c00 |
| 2 | sem \n no fim do ficheiro | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37278==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x6f3c997e00e8 at pc 0x63ee6565dba5 bp 0x7ffe7908ed80 sp 0x7ffe7908ed70 |
| 3 | linha em branco no meio | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37280==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x6d47bb3e00e8 at pc 0x644055a47ba5 bp 0x7ffda8c21d90 sp 0x7ffda8c21d80 |
| 4 | linha em branco no fim | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37282==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x774e511e00e8 at pc 0x5d8e9008cba5 bp 0x7ffdfc9c3fc0 sp 0x7ffdfc9c3fb0 |
| 5 | espaços no fim das linhas | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37284==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x7bef72be00e8 at pc 0x61577579eba5 bp 0x7ffce8b8e8c0 sp 0x7ffce8b8e8b0 |
| 6 | espaços/tab antes do número | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37286==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x76f9a5fe00e8 at pc 0x5f119b433ba5 bp 0x7ffdfecc3750 sp 0x7ffdfecc3740 |
| 7 | espaços no início da linha | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37288==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x77092ade00e8 at pc 0x602dab7b4ba5 bp 0x7ffd0accfc00 sp 0x7ffd0accfbf0 |
| 8 | Task3 sem argumento | ℹ️ INFO: pára de processar | 'Task1 5\n\n' |
| 9 | Task3 com argumento não numérico | ℹ️ INFO: pára de processar | 'Task1 5\n\n' |
| 10 | Task desconhecida (Task9) | ❌ CRASH/EXIT≠0 | rc=-6 |
| 11 | linha de lixo | ❌ CRASH/EXIT≠0 | rc=-6 |
| 12 | Task3 com número gigante (>int) | ❌ CRASH/EXIT≠0 | rc=-6 |
| 13 | Task3 com 2 argumentos | ❌ CRASH/EXIT≠0 | rc=-6 |
| 14 | Task1 com argumento extra | ❌ CRASH/EXIT≠0 | rc=-6 |

## C. validação do .map (ids fora de {1..C})

| # | Caso | Veredicto | Detalhe |
|---|---|---|---|
| 1 | ligação com cidade 0 | ✅ OK (sem crash) | 'NONE' |
| 2 | ligação com cidade C+1 | ✅ OK (sem crash) | 'NONE' |
| 3 | ligação com id negativo | ✅ OK (sem crash) | 'NONE' |
| 4 | ligação com id enorme | ✅ OK (sem crash) | 'NONE' |

## D. validação do .position (deve terminar SEM output)

| # | Caso | Veredicto | Detalhe |
|---|---|---|---|
| 1 | coordenada X > Xmax | ✅ OK | sem .results (correcto) |
| 2 | coordenada Y > Ymax | ✅ OK | sem .results (correcto) |
| 3 | coordenada 0 | ✅ OK | sem .results (correcto) |
| 4 | coordenada negativa | ✅ OK | sem .results (correcto) |
| 5 | falta uma cidade (menos linhas) | ✅ OK | sem .results (correcto) |
| 6 | id duplicado (falta cidade 3) | ❌ FALHA | .results criado (53 bytes) mas devia não haver output |
| 7 | id fora de {1..C} (4) | ✅ OK | sem .results (correcto) |
| 8 | id 0 | ✅ OK | sem .results (correcto) |
| 9 | valor não numérico | ✅ OK | sem .results (correcto) |
| 10 | linha incompleta | ✅ OK | sem .results (correcto) |
| 11 | ficheiro vazio | ✅ OK | sem .results (correcto) |
| 12 | Xmax=0 | ✅ OK | sem .results (correcto) |
| 13 | só cabeçalho | ✅ OK | sem .results (correcto) |
| 14 | coordenada decimal (1.5) | ✅ OK | sem .results (correcto) |

## E. validação do .map (cabeçalho)

| # | Caso | Veredicto | Detalhe |
|---|---|---|---|
| 1 | C=0 | ✅ OK | sem .results (correcto) |
| 2 | C negativo | ✅ OK | sem .results (correcto) |
| 3 | L negativo | ✅ OK | sem .results (correcto) |
| 4 | ficheiro vazio | ✅ OK | sem .results (correcto) |
| 5 | só um número | ✅ OK | sem .results (correcto) |
| 6 | cabeçalho não numérico | ✅ OK | sem .results (correcto) |

## F. invocação / nomes de ficheiros

| # | Caso | Veredicto | Detalhe |
|---|---|---|---|
| 1 | nome com vários pontos (a.b.quests) | ✅ OK | 0.00s |
| 2 | caminho relativo ./x.quests ./x.map ./x.position | ✅ OK | 0.00s |
| 3 | caminho com directório com ponto (dir.v1/t.quests) | ✅ OK | 0.00s |
| 4 | nome só números (013.quests) | ✅ OK | 0.00s |
| 5 | nome com espaço (a b.quests) | ✅ OK | 0.00s |
| 6 | nome com 200 caracteres | ✅ OK | 0.00s |
| 7 | mesmo nome base nos 3 (x.quests x.map x.position) | ✅ OK | 0.00s |
| 8 | 0 argumentos | ✅ OK | sem output |
| 9 | 2 argumentos | ✅ OK | sem output |
| 10 | 4 argumentos | ✅ OK | sem output |
| 11 | ficheiro .quests não existe | ✅ OK | sem output |
| 12 | ficheiro .map não existe | ✅ OK | sem output |
| 13 | ficheiro .position não existe | ✅ OK | sem output |
| 14 | extensão errada (.txt) | ✅ OK | sem output |
| 15 | extensões trocadas (.map .quests .position) | ✅ OK | sem output |
| 16 | sem extensão | ✅ OK | sem output |
| 17 | duas .quests e nenhum .map | ✅ OK | sem output |
| 18 | extensão com maiúsculas (.QUESTS) | ✅ OK | sem output |
| 19 | string vazia como argumento | ✅ OK | sem output |
| 20 | argumento só '.quests' sem nome | ✅ OK | sem output |

## H. Task5 - ligação mínima entre clusters

| # | Caso | Veredicto | Detalhe |
|---|---|---|---|
| 1 | 2 cidades isoladas (√2 -> 1.41) | ✅ OK | 0.01s |
| 2 | 2 cidades na MESMA coordenada (distância 0.00) | ✅ OK | 0.00s |
| 3 | soma exacta vs soma de arredondados (3×√2 = 4.24, não 4.23) | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37343==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x70eae83e0060 at pc 0x56a063503ba5 bp 0x7ffccc570ee0 sp 0x7ffccc570ed0 |
| 4 | 1 só cluster -> 'Task5 0.00' e nenhuma ligação | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37345==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x6f12123e00e0 at pc 0x5ab2b8159ba5 bp 0x7ffe4b7205b0 sp 0x7ffe4b7205a0 |
| 5 | C=1 (uma cidade) | ℹ️ INFO | 0.01s linha 2: 1 cluster -> imprimiu 'Task6 s -2' (ambíguo: não há restauros, extra 0.00) |
| 6 | cidades todas numa recta (colineares) | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37348==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x7994235e00b8 at pc 0x556ff893dba5 bp 0x7ffcc2a0e740 sp 0x7ffcc2a0e730 |
| 7 | cidades todas na mesma vertical, ordem de ids trocada | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37350==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x7985da9e00b8 at pc 0x57ecb4356ba5 bp 0x7ffe4dc75450 sp 0x7ffe4dc75440 |
| 8 | aleatório MST única: 6 cidades, 3 clusters | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37358==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x742e9ffe00e8 at pc 0x56fa6d1d0ba5 bp 0x7ffea6a4aa20 sp 0x7ffea6a4aa10 |
| 9 | aleatório MST única: 10 cidades, 4 clusters | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37363==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x7b089e3e00f8 at pc 0x57cdfbc38ba5 bp 0x7ffec6787500 sp 0x7ffec67874f0 |
| 10 | aleatório MST única: 15 cidades, 6 clusters | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37365==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x7770113e0178 at pc 0x59a7a35baba5 bp 0x7fffcb4a94d0 sp 0x7fffcb4a94c0 |
| 11 | aleatório MST única: 25 cidades, 9 clusters | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37367==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x70af269e02b0 at pc 0x64eb071c8ba5 bp 0x7ffdfe679cc0 sp 0x7ffdfe679cb0 |
| 12 | aleatório MST única: 40 cidades, 14 clusters | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37369==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x797377de0380 at pc 0x60618159cba5 bp 0x7fff57d61e90 sp 0x7fff57d61e80 |
| 13 | aleatório MST única: 60 cidades, 30 clusters | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37371==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x768bd63e04f0 at pc 0x5698279a6ba5 bp 0x7ffcabf2f130 sp 0x7ffcabf2f120 |
| 14 | aleatório MST única: 60 cidades, 60 clusters | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37373==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x703f047e03b0 at pc 0x61eba6a8aba5 bp 0x7ffe1ce70440 sp 0x7ffe1ce70430 |
| 15 | aleatório MST única: 50 cidades, 2 clusters | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37375==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x7321fd9e04c8 at pc 0x570ff1145ba5 bp 0x7ffdd292c550 sp 0x7ffdd292c540 |
| 16 | coordenadas até 2·10^9 (dist² perto de 2^63) | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37377==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x6d1b35fe0100 at pc 0x6241a7f29ba5 bp 0x7ffd5dc0af40 sp 0x7ffd5dc0af30 |
| 17 | grelha 5×5 (empates por todo o lado): válido e total óptimo | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37379==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x7bccd89e0200 at pc 0x5575de272ba5 bp 0x7ffd3791e2e0 sp 0x7ffd3791e2d0 |
| 18 | 6 cidades TODAS na mesma coordenada (empates totais) | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37381==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x6f03dcde00b8 at pc 0x5ea4fbbb5ba5 bp 0x7fff0394e240 sp 0x7fff0394e230 |
| 19 | 100 cidades coords 1..10 (muitos empates) | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37383==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x6de9841e05d0 at pc 0x5f5fada5cba5 bp 0x7ffda87fa3b0 sp 0x7ffda87fa3a0 |
| 20 | Task5 repetida 3× (resposta tem de ser idêntica) | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37385==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x6da6eb1e02f8 at pc 0x5a670b647ba5 bp 0x7ffd20c01b20 sp 0x7ffd20c01b10 |
| 21 | Task5 NÃO pode alterar os clusters (Task1-4 depois) | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37393==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x73ca98de02f8 at pc 0x59e429bceba5 bp 0x7ffe143214f0 sp 0x7ffe143214e0 |
| 22 | Task5 com CRLF no .quests | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37395==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x701c999e02f8 at pc 0x5f501fb6aba5 bp 0x7fff5c673370 sp 0x7fff5c673360 |
| 23 | Task5 sem \n final | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37397==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x756ae99e02f8 at pc 0x5d9ba5dabba5 bp 0x7ffedfb62990 sp 0x7ffedfb62980 |
| 24 | 'Task5 7' (argumento a mais) | ❌ CRASH/EXIT≠0 | rc=-6 |
| 25 | linha em branco antes de Task5 | ❌ CRASH/EXIT≠0 | rc=-6 |
| 26 | 'task5' em minúsculas | ❌ CRASH/EXIT≠0 | rc=-6 |

## I. Task6 - rota de restauro

| # | Caso | Veredicto | Detalhe |
|---|---|---|---|
| 1 | 2 clusters, s = extremo da ligação (lo) | ✅ OK | 0.01s |
| 2 | 2 clusters, s = extremo da ligação (hi) | ✅ OK | 0.01s |
| 3 | 2 clusters, s = cidade longe (3.ª cidade no mesmo cluster) | ❌ FALHA | 0.01s linha 2 'Task6 3': passo 1 (3 1): distância esperada 125.87, obtida 125.00 |
| 4 | estrela com hub no centro, s = hub | ❌ CRASH/EXIT≠0 | sinal SIGSEGV / ASan: ==37405==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x7b095d3e00b0 at pc 0x5edb8a6a5ba5 bp 0x7ffc4d0a80b0 sp 0x7ffc4d0a80a0 |
| 5 | estrela com hub no centro, s = folha | ❌ CRASH/EXIT≠0 | sinal SIGSEGV / ASan: ==37407==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x75ec4dde00b0 at pc 0x5ad5735d5ba5 bp 0x7ffd4e1145a0 sp 0x7ffd4e114590 |
| 6 | estrela grande: hub + 8 folhas, todas as partidas | ❌ CRASH/EXIT≠0 | sinal SIGSEGV / ASan: ==37409==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x73f5845e00b0 at pc 0x635f5a14eba5 bp 0x7fff7ee86980 sp 0x7fff7ee86970 |
| 7 | aleatório exacto: 4 cidades, 3 clusters (2 ligações), 4 partidas | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37411==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x764352de0080 at pc 0x614b2af60ba5 bp 0x7fffa47d50e0 sp 0x7fffa47d50d0 |
| 8 | aleatório exacto: 6 cidades, 4 clusters (3 ligações), 4 partidas | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37413==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x77ca3d9e00e8 at pc 0x5c47a7eecba5 bp 0x7ffdc33b6d80 sp 0x7ffdc33b6d70 |
| 9 | aleatório exacto: 9 cidades, 5 clusters (4 ligações), 4 partidas | ❌ CRASH/EXIT≠0 | sinal SIGSEGV / ASan: ==37415==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x72af0cbe00f0 at pc 0x5cbc4cf82ba5 bp 0x7ffedf61f5f0 sp 0x7ffedf61f5e0 |
| 10 | aleatório exacto: 12 cidades, 7 clusters (6 ligações), 4 partidas | ❌ CRASH/EXIT≠0 | sinal SIGSEGV / ASan: ==37417==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x6d40a6fe0100 at pc 0x57e70d6daba5 bp 0x7ffc45e082b0 sp 0x7ffc45e082a0 |
| 11 | aleatório exacto: 14 cidades, 9 clusters (8 ligações), 4 partidas | ❌ CRASH/EXIT≠0 | sinal SIGSEGV / ASan: ==37419==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x74066c3e0178 at pc 0x5e4367c20ba5 bp 0x7fffb4617850 sp 0x7fffb4617840 |
| 12 | aleatório exacto: 16 cidades, 12 clusters (11 ligações), 4 partidas | ❌ CRASH/EXIT≠0 | sinal SIGSEGV / ASan: ==37421==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x752b971e0180 at pc 0x6107f1dddba5 bp 0x7fffdef7d940 sp 0x7fffdef7d930 |
| 13 | aleatório exacto: 20 cidades, 12 clusters (11 ligações), 4 partidas | ❌ CRASH/EXIT≠0 | sinal SIGSEGV / ASan: ==37423==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x785950be0230 at pc 0x570bbb10bba5 bp 0x7ffd00174c90 sp 0x7ffd00174c80 |
| 14 | 13 ligações = 14 clusters (óptimo exacto verificado) | ❌ CRASH/EXIT≠0 | sinal SIGSEGV / ASan: ==37429==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x7be8199e0200 at pc 0x60f14bb58ba5 bp 0x7ffe87b55b60 sp 0x7ffe87b55b50 |
| 15 | 14 ligações = 15 clusters (óptimo exacto verificado) | ❌ CRASH/EXIT≠0 | sinal SIGSEGV / ASan: ==37433==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x78bd735e02f8 at pc 0x55b8d934fba5 bp 0x7ffd7a2db4a0 sp 0x7ffd7a2db490 |
| 16 | 15 ligações = 16 clusters (LIMITE da Task6, óptimo exacto verificado) | ❌ CRASH/EXIT≠0 | sinal SIGSEGV / ASan: ==37435==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x78f5e5de0300 at pc 0x5e1e25f05ba5 bp 0x7ffef110dd70 sp 0x7ffef110dd60 |
| 17 | 16 clusters todos isolados (16 cidades), limite da Task6 | ❌ CRASH/EXIT≠0 | sinal SIGSEGV / ASan: ==37437==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x6e142b9e0120 at pc 0x613bcde7aba5 bp 0x7fff45ebf410 sp 0x7fff45ebf400 |
| 18 | Task5 repetida entre as Task6 (mesmas ligações cada vez) | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37439==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x75e62b7e00f8 at pc 0x5da83641aba5 bp 0x7ffd507cc390 sp 0x7ffd507cc380 |
| 19 | Task6 repetida várias vezes e partidas diferentes | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37441==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x6f8fb0fe00f8 at pc 0x5d28cd753ba5 bp 0x7ffcfecc9d80 sp 0x7ffcfecc9d70 |
| 20 | Task6 NÃO pode alterar clusters/posições (Task1-4 depois) | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37443==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x71ab907e00f8 at pc 0x60a7d970cba5 bp 0x7ffef663ee00 sp 0x7ffef663edf0 |
| 21 | cidade de partida fora do mapa: 0, -1, C+1, 21 | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37445==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x76e44c7e00f8 at pc 0x601438839ba5 bp 0x7ffec19e4a40 sp 0x7ffec19e4a30 |
| 22 | fora do mapa com 1 só cluster (continua a ser -2) | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37447==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x7b6994fe0080 at pc 0x5a2ddcd9cba5 bp 0x7ffeff4053a0 sp 0x7ffeff405390 |
| 23 | 1 só cluster: Task6 válida -> 'Task6 0.00' sem passos | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37449==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x7087183e0080 at pc 0x5f5cbb92fba5 bp 0x7ffe83554b90 sp 0x7ffe83554b80 |
| 24 | coordenadas até 2·10^9 na Task6 | ❌ CRASH/EXIT≠0 | sinal SIGSEGV / ASan: ==37451==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x7069d79e00f8 at pc 0x653f34adaba5 bp 0x7ffd2d31ef10 sp 0x7ffd2d31ef00 |
| 25 | grelha 4×4 isolada = 16 clusters, Task5+Task6 (empates) | ❌ CRASH/EXIT≠0 | sinal SIGSEGV / ASan: ==37453==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x6d94f19e0120 at pc 0x61f2c257cba5 bp 0x7ffd26f27250 sp 0x7ffd26f27240 |
| 26 | 6 cidades na mesma coordenada, Task6 (todas as distâncias 0) | ❌ CRASH/EXIT≠0 | sinal SIGSEGV / ASan: ==37455==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x719b475e00b8 at pc 0x57c17a73cba5 bp 0x7ffe7edd6030 sp 0x7ffe7edd6020 |
| 27 | s numa posição interior de um cluster grande (não é extremo de ligação) | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37457==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x6fb1d47e0100 at pc 0x62fd27345ba5 bp 0x7ffce4f86020 sp 0x7ffce4f86010 |
| 28 | 'Task6' sem argumento | ❌ CRASH/EXIT≠0 | rc=-6 |
| 29 | 'Task6 abc' | ❌ CRASH/EXIT≠0 | rc=-6 |
| 30 | 'Task6 1 2' (argumento a mais) | ❌ CRASH/EXIT≠0 | rc=-11 |
| 31 | 'Task6 1.5' (decimal) | ❌ CRASH/EXIT≠0 | rc=-11 |
| 32 | 'Task6 99999999999' (> int) | ❌ CRASH/EXIT≠0 | rc=-6 |
| 33 | 'Task6 +2' | ❌ CRASH/EXIT≠0 | rc=-11 |
| 34 | 'Task6' com tab/vários espaços antes do número | ❌ CRASH/EXIT≠0 | rc=-11 |

## J. mistura de todas as tarefas (Task1-6)

| # | Caso | Veredicto | Detalhe |
|---|---|---|---|
| 1 | aleatório #1: 12 cidades, 7 clusters, 11 tarefas | ❌ CRASH/EXIT≠0 | sinal SIGSEGV / ASan: ==37472==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x721e6c9e0100 at pc 0x5e8385427ba5 bp 0x7ffc8c8d65b0 sp 0x7ffc8c8d65a0 |
| 2 | aleatório #2: 30 cidades, 6 clusters, 11 tarefas | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37474==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x799560de02f8 at pc 0x6528dc93cba5 bp 0x7ffcd50d2380 sp 0x7ffcd50d2370 |
| 3 | aleatório #3: 20 cidades, 8 clusters, 18 tarefas | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37476==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x7037aa5e0230 at pc 0x5707135a4ba5 bp 0x7fff9900b7a0 sp 0x7fff9900b790 |
| 4 | aleatório #4: 8 cidades, 7 clusters, 20 tarefas | ❌ CRASH/EXIT≠0 | sinal SIGSEGV / ASan: ==37478==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x754e2ebe00f0 at pc 0x60df5744bba5 bp 0x7fff315a36d0 sp 0x7fff315a36c0 |
| 5 | aleatório #5: 20 cidades, 10 clusters, 16 tarefas | ❌ CRASH/EXIT≠0 | sinal SIGSEGV / ASan: ==37480==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x720350fe0230 at pc 0x56618a73eba5 bp 0x7ffef65d4380 sp 0x7ffef65d4370 |
| 6 | aleatório #6: 20 cidades, 7 clusters, 19 tarefas | ❌ CRASH/EXIT≠0 | sinal SIGABRT / ASan: ==37482==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x76a2e0de0230 at pc 0x63e778998ba5 bp 0x7ffc9e421fe0 sp 0x7ffc9e421fd0 |
| 7 | 200 linhas alternando Task5/Task6/Task3 (estado preservado, sem fugas) | ❌ CRASH/EXIT≠0 | sinal SIGSEGV / ASan: ==37484==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x72ea2a1e0230 at pc 0x62daa7e37ba5 bp 0x7ffca978c460 sp 0x7ffca978c450 |

**Total: 140 casos, 88 falhas.**
