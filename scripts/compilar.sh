#!/bin/bash

# Compila as três versões em C com as mesmas opções (-Wall -pthread).
# Deve ser executado a partir da raiz do repositório.

gcc -Wall -pthread src/simulacao_seq.c src/comum.c -o simulacao_seq
gcc -Wall -pthread src/simulacao_proc.c src/comum.c -o simulacao_proc
gcc -Wall -pthread src/simulacao_threads.c src/comum.c -o simulacao_threads
echo "Compilação concluída"
