#!/bin/bash

# Uso: scripts/estatisticas.sh medicoes/tempos.txt
# Mostra, por solução: execuções, média, mínimo e máximo (em segundos).

if [ $# -ne 1 ]
then
echo "Uso: $0 ficheiro_de_tempos"
exit 1
fi

echo "solucao execucoes media minimo maximo"
gawk '
{
s=$1
n[s]++
soma[s]+=$3
if(n[s]==1 || $3<min[s]) min[s]=$3
if(n[s]==1 || $3>max[s]) max[s]=$3
}
END{
for(s in n)
printf "%s %d %.3f %.3f %.3f\n", s, n[s], soma[s]/n[s], min[s], max[s]
}' $1 | sort
