#!/bin/bash

# Uso: scripts/simulacao_scripts.sh texto saida nome1 dic1 nome2 dic2 nome3 dic3
# Executa sequencialmente a simulação do TP1 (simulacao.sh) para os três conjuntos
# e guarda os resultados no formato do TP2: nome;substituidas;original;abreviado;poupanca
# Deve ser executado a partir da raiz do repositório.

if [ $# -ne 8 ]
then
echo "Uso: $0 texto saida nome1 dic1 nome2 dic2 nome3 dic3"
exit 1
fi

texto=$1
saida=$2

if [ ! -f $texto ]
then
echo "Erro: o ficheiro $texto não existe"
exit 1
fi

# Criar (ou esvaziar) o ficheiro de saída
> $saida

# Simula um conjunto: $1 = nome, $2 = ficheiro do dicionário
SimularUm()
{
if [ ! -f $2 ]
then
echo "Erro: o ficheiro $2 não existe"
exit 1
fi
linha=$(scripts/simulacao.sh $2 $texto | tr -d '%' | gawk '
$2=="substituidas:"{s=$3}
$2=="originais:"{o=$3}
$2=="apos"{a=$4}
$1=="Poupanca:"{p=$2}
END{print s ";" o ";" a ";" p}')
echo "$1;$linha" >> $saida
}

SimularUm $3 $4
SimularUm $5 $6
SimularUm $7 $8
