# Arquitetura

O Mini Banco de Dados usa um arquivo append-only como fonte de verdade e um índice em memória para leitura rápida.

## Fluxo de Escrita

1. O comando `put` valida a chave.
2. A operação `PUT` é anexada ao arquivo de log.
3. O índice em memória é atualizado com o valor mais recente.

## Fluxo de Exclusão

1. O comando `delete` verifica se a chave existe.
2. A operação `DEL` é anexada ao arquivo de log.
3. A chave é removida do índice em memória.

## Rebuild

Na inicialização, o banco lê o arquivo do começo ao fim. Operações `PUT` adicionam ou substituem chaves. Operações `DEL` removem chaves.

## Compactação

A compactação cria um arquivo temporário contendo somente os registros ativos e substitui o arquivo antigo.
