#!/bin/bash

# Uso: scripts/criar_teste_grande.sh texto vezes saida
# Repete o texto de teste o número de vezes indicado.

if [ $# -ne 3 ]
then
echo "Uso: $0 texto vezes saida"
exit 1
fi

> $3
n=0
while [ $n -lt $2 ]
do
cat $1 >> $3
n=$((n+1))
done
wc -l $3
