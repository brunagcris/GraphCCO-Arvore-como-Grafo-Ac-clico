GraphCCO

Projeto de geração e análise de árvores arteriais sintéticas usando uma versão simplificada do método CCO.

Conteúdo:
- `src/` : código-fonte C++ (C++17)
- `include/` : headers
- `python/` : scripts para plotagem
- `data/` : exemplos gerados
- `docs/` : documentação e parâmetros

Build:
```sh
make
```

Execução exemplo:
```sh
./bin/graphcco -n 5 -seed 12345 -o data/tree
```

Gerará `data/tree.dot`, `data/tree.vtk` e `data/tree_nodes.csv`.
