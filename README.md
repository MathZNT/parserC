# Parser C

Coleção de parsers escritos em C, com foco em segurança de memória, tratamento explícito de erros e estruturas opacas.

## Arquitetura e Convenções

- **Encapsulamento:** detalhes internos das estruturas ficam nos arquivos `.c`; os headers `.h` expõem apenas os tipos opacos e as funções públicas.
- **Gerenciamento de memória:** cada parser fornece sua função de liberação (`*_free`) e garante limpeza de recursos em caminhos de erro.
- **Retorno de status:** operações de leitura/parsing retornam enums de status para distinguir erros de argumentos, I/O, sintaxe ou falta de memória.

## Parsers

### INI (`ini_parser`) — Implementado
Parser linha a linha baseado em `FILE*` para arquivos `.ini`.
- Suporta chaves globais na seção `default`, seções nomeadas `[secao]` e comentários com `;` ou `#`.
- Ignora linhas vazias e apara espaços em branco nas extremidades de seções, chaves e valores.
- Permite consulta por nome e por índice (`_at`).
