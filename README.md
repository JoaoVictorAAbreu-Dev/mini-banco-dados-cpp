# Mini Banco de Dados em C++

Mini banco de dados `key/value` em C++ para portfólio técnico. O projeto demonstra persistência em arquivo, índice em memória, CLI interativa, testes automatizados, CMake e organização limpa de código.

## Objetivo

O objetivo é implementar uma base de dados simples, mas com decisões reais de engenharia:

- gravação append-only;
- reconstrução de índice ao iniciar;
- exclusão via tombstone;
- compactação de arquivo;
- comandos estáveis para uso via terminal;
- testes cobrindo o ciclo de vida da persistência.

## Stack

- C++17 no CMake;
- implementação compatível com compiladores mais antigos quando possível;
- CMake e CTest;
- GitHub Actions para build e testes.

## Arquitetura

- `include/minidb/`: contratos internos da biblioteca.
- `src/database.cpp`: engine append-only, índice e compactação.
- `src/command_parser.cpp`: parser de comandos da CLI.
- `src/main.cpp`: interface interativa.
- `tests/test_main.cpp`: suíte de testes sem dependências externas.

O arquivo de dados usa linhas no formato:

```text
PUT<TAB>key<TAB>value
DEL<TAB>key<TAB>
```

Ao iniciar, o banco relê o log e reconstrói o índice em memória. A compactação regrava somente as chaves ativas.

## Comandos

```text
put <key> <value>
get <key>
delete <key>
list
compact
stats
help
exit
```

Exemplo:

```text
put language C++
get language
stats
compact
exit
```

## Como Compilar com CMake

```powershell
cmake -S . -B build
cmake --build build
ctest --test-dir build
```

## Como Compilar sem CMake

Ambientes Windows simples podem usar `g++` diretamente:

```powershell
g++ -std=c++11 -Iinclude src\database.cpp src\command_parser.cpp src\main.cpp -o mini-db.exe
g++ -std=c++11 -Iinclude src\database.cpp src\command_parser.cpp tests\test_main.cpp -o minidb_tests.exe
.\minidb_tests.exe
```

## Como Executar

Arquivo padrão:

```powershell
.\mini-db.exe
```

Arquivo customizado:

```powershell
.\mini-db.exe --data data\demo.log
```

## Testes

A suíte cobre:

- escrita e leitura;
- sobrescrita de chave;
- exclusão;
- reconstrução do índice após reiniciar;
- compactação;
- rejeição de chave inválida;
- parser preservando valores com espaços.

## Limitações

- Não há concorrência entre múltiplos processos.
- O formato atual não escapa tabs ou quebras de linha em valores.
- O índice fica em memória.
- Não há transações ACID completas.

## Roadmap

- Suporte a escaping no formato de arquivo.
- Benchmarks de escrita/leitura.
- Locks de arquivo.
- Exportação para JSON.
- Modo batch para execução de scripts.
