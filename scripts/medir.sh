#!/bin/bash

# Uso: scripts/medir.sh texto repeticoes
# Mede o tempo total das três simulações em cada uma das quatro soluções.
# Cada ronda executa as quatro soluções por ordem, para repartir por todas
# a variação de carga do sistema.
# Deve ser executado a partir da raiz do repositório.

if [ $# -ne 2 ]
then
echo "Uso: $0 texto repeticoes"
exit 1
fi

texto=$1
n=$2
dic="contracao data/abreviaturas_contracao.txt truncagem data/abreviaturas_truncagem.txt metodo3 data/abreviaturas_metodo3.txt"

> medicoes/tempos.txt

i=1
while [ $i -le $n ]
do
/usr/bin/time -f "%e" -o medicoes/tmp.txt scripts/simulacao_scripts.sh $texto resultados/m_scripts.csv $dic > /dev/null
echo "scripts $i $(cat medicoes/tmp.txt)" >> medicoes/tempos.txt

/usr/bin/time -f "%e" -o medicoes/tmp.txt ./simulacao_seq $texto resultados/m_seq.csv $dic > /dev/null
echo "seq $i $(cat medicoes/tmp.txt)" >> medicoes/tempos.txt

/usr/bin/time -f "%e" -o medicoes/tmp.txt ./simulacao_proc $texto resultados/m_proc.csv $dic > /dev/null
echo "proc $i $(cat medicoes/tmp.txt)" >> medicoes/tempos.txt

/usr/bin/time -f "%e" -o medicoes/tmp.txt ./simulacao_threads $texto resultados/m_threads.csv $dic > /dev/null
echo "threads $i $(cat medicoes/tmp.txt)" >> medicoes/tempos.txt

echo "Ronda $i de $n concluída"
i=$((i+1))
done

rm medicoes/tmp.txt
