#!/bin/bash

# Uso: scripts/validar.sh texto
# Corre as quatro soluções com o mesmo texto e compara os resultados (sem ordem).
# Deve ser executado a partir da raiz do repositório.

if [ $# -ne 1 ]
then
echo "Uso: $0 texto"
exit 1
fi

texto=$1
dic="contracao data/abreviaturas_contracao.txt truncagem data/abreviaturas_truncagem.txt metodo3 data/abreviaturas_metodo3.txt"

scripts/simulacao_scripts.sh $texto resultados/v_scripts.csv $dic
./simulacao_seq $texto resultados/v_seq.csv $dic
./simulacao_proc $texto resultados/v_proc.csv $dic
./simulacao_threads $texto resultados/v_threads.csv $dic

sort resultados/v_scripts.csv > resultados/v_ref.ord

for s in seq proc threads
do
sort resultados/v_$s.csv > resultados/v_$s.ord
cmp -s resultados/v_ref.ord resultados/v_$s.ord
if [ $? -eq 0 ]
then
echo "$s: igual ao script do TP1"
else
echo "$s: DIFERENTE do script do TP1"
fi
done
