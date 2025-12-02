#!/bin/bash
# Script para compilar e executar o projeto GraphCCO

echo "===== Compilando GraphCCO ====="
cd /c/workspace
make clean
make

if [ $? -eq 0 ]; then
    echo ""
    echo "===== Compilação bem-sucedida! ====="
    echo ""
    echo "===== Executando com N=5 nós terminais ====="
    mkdir -p data
    ./bin/graphcco -n 5 -seed 12345 -o data/tree
    
    echo ""
    echo "===== Arquivos gerados ====="
    ls -lh data/tree*
    
    echo ""
    echo "===== Conteúdo do CSV (nós) ====="
    head -10 data/tree_nodes.csv
else
    echo "Erro na compilação!"
    exit 1
fi
