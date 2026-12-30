# Projeto_SO_TP2_David_Destapado

Trabalho Prático 2 de Sistemas Operativos (Engenharia Informática, ESTG-IPBeja).

Continuação do [TP1](https://github.com/DavidDestapado/Projeto_SO_David_Destapado). Implementa em C a simulação da escrita com os três conjuntos de abreviaturas do TP1 (contração, truncagem e método livre) e compara o tempo total das três simulações em quatro soluções: scripts Linux, C sequencial, C com processos (`fork`, `wait`) e C com threads (`pthread`).

Autor: David Destapado

## Requisitos

- Linux com Bash
- `gcc` (testado com a versão 15.2.0) e suporte para `pthread`
- `gawk` e os comandos usuais (`sed`, `tr`, `sort`, `cut`, `grep`)
- `/usr/bin/time` (pacote `time`: `sudo apt install time`)

## Estrutura

```
data/        texto de teste e dicionários do TP1 (cópias, o TP1 não foi alterado)
src/         código C (comum.c, comum.h, simulacao_seq.c, simulacao_proc.c, simulacao_threads.c)
scripts/     scripts Bash (compilar, simulação do TP1, validação, medição, estatísticas)
resultados/  ficheiros .csv com os resultados de cada solução
medicoes/    registos das medições, estatísticas e informação do sistema
relatorio/   relatório do trabalho
```

## Regra de substituição (herdada do TP1)

Todas as implementações aplicam a mesma regra:

1. O texto passa a minúsculas, incluindo as maiúsculas acentuadas.
2. São letras apenas `a-z` e `á à â ã é ê í ó ô õ ú ç ü`. Qualquer outro carácter (espaços, pontuação, números, hífenes, `ª`, `º`) é separador de palavras.
3. Uma palavra é uma sequência de letras. É substituída pela abreviatura se existir **exatamente** no dicionário (palavra completa); se não existir (palavra desconhecida), fica como está.
4. Os caracteres contam-se em **letras** (caracteres UTF-8, não bytes). Não se contam espaços nem pontuação.
5. Poupança (%) = (Caracteres original − Caracteres abreviado) / Caracteres original × 100.

Ambiguidades: os dicionários foram validados (`medicoes/validacao_dicionarios.txt`): todas as linhas têm duas colunas, nenhuma abreviatura serve duas palavras e nenhuma palavra tem duas abreviaturas. Limitações do C: palavras com mais de cerca de 60 letras são truncadas e as linhas lidas em blocos de 999 bytes (no corpus as linhas têm cerca de 70 caracteres).

## Formato dos resultados

Cada execução produz três registos, um por conjunto de abreviaturas, com cinco campos separados por `;`:

```
conjunto;palavras_substituidas;caracteres_originais;caracteres_abreviados;poupanca
```

Nas versões concorrentes a escrita é protegida por um mutex, por isso a ordem dos registos pode variar.

## Compilação

```bash
scripts/compilar.sh
```

Equivale a compilar cada versão com `gcc -Wall -pthread src/simulacao_X.c src/comum.c -o simulacao_X`.

## Execução

Todos os programas e o script recebem os mesmos argumentos: texto, ficheiro de saída e três pares (nome, dicionário). A partir da raiz do repositório:

```bash
DIC="contracao data/abreviaturas_contracao.txt truncagem data/abreviaturas_truncagem.txt metodo3 data/abreviaturas_metodo3.txt"
scripts/simulacao_scripts.sh data/teste.txt resultados/scr.csv $DIC
./simulacao_seq data/teste.txt resultados/seq.csv $DIC
./simulacao_proc data/teste.txt resultados/proc.csv $DIC
./simulacao_threads data/teste.txt resultados/thr.csv $DIC
```

## Validação funcional

Corre as quatro soluções com o mesmo texto e compara os resultados, ignorando a ordem dos registos:

```bash
scripts/validar.sh data/teste.txt
```

## Medição dos tempos

O texto grande é o `teste.txt` repetido 50 vezes (100 000 linhas), igual para todas as soluções. Cada ronda executa as quatro soluções por ordem, durante 10 rondas:

```bash
scripts/criar_teste_grande.sh data/teste.txt 50 data/teste_grande.txt
scripts/medir.sh data/teste_grande.txt 10
scripts/estatisticas.sh medicoes/tempos.txt
```

O `medir.sh` escreve em `medicoes/tempos.txt`, que se renomeou depois de cada medição: `tempos_grande.txt` e `tempos_pequeno.txt` (texto original de 2000 linhas). O ficheiro `teste_grande.txt` não está no repositório (gera-se com o script).

## Resultados (média de 10 execuções, tempo total das três simulações)

| Solução | Texto grande (100 000 linhas) | Texto original (2000 linhas) |
|---|---|---|
| Scripts Linux | 11,40 s | 0,504 s |
| C sequencial | 2,07 s | 0,076 s |
| C com processos | 0,70 s | 0,035 s |
| C com threads | 0,67 s | 0,045 s |

Mínimos, máximos e execuções individuais: `medicoes/`. Equipamento e compilador: `medicoes/sistema.txt` (Ubuntu 26.04, gcc 15.2.0, AMD Ryzen 7 5700U em máquina virtual com 4 CPUs, compilação com `-Wall -pthread`, sem otimização).

## Nota

Foi utilizado um assistente de IA (Claude) como apoio à análise, à explicação de comandos e funções POSIX e à depuração.
