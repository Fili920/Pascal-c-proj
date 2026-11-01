Trabalho Prático de Compiladores - Fase 1: Analisador Léxico, Sintático e Gerador de AST

Disciplina: Compiladores (DCC-FCUP)

Ano Letivo: 2026/2027

Data de Entrega: 8 de Novembro de 2026

1. Visão Geral do Projeto

Este projeto implementa a primeira fase de um compilador para um subconjunto da linguagem de programação Pascal. É constituído pelas seguintes componentes:

Análise Léxica (Scanner): Desenvolvida em Flex, é responsável por transformar o fluxo de caracteres de entrada em tokens, gerir maiúsculas/minúsculas (case-insensitivity), tratar comentários multilinha ({ ... } e (* ... *)), controlar a contagem de linhas e passar os valores literais para o analisador sintático.

Análise Sintática (Parser): Desenvolvida em Bison, implementa regras gramaticais para validar a sintaxe da linguagem, aplicar precedências e associatividades de operadores, e resolver ambiguidades (como o problema do else pendente).

Árvore de Sintaxe Abstrata (AST): Construída dinamicamente durante a análise sintática através de estruturas de dados em C (Expr e Cmd) definidas no ficheiro ast.h e instanciadas pelas funções auxiliares em ast.c.

2. Subconjunto de Pascal Suportado

Expressões (Expr)

Operações Aritméticas: Adição (+), Subtracção (-), Multiplicação (*), Divisão real (/), Divisão inteira (div), Módulo (mod) e Menos unário (-).

Operações Lógicas/Booleanas: Operadores lógicos and, or, not e literais booleanos (true, false).

Expressões Relacionais: Igualdade (=), Desigualdade (<>), Maior (>), Menor (<), Maior ou Igual (>=) e Menor ou Igual (<=).

Literais e Identificadores: Inteiros, Literais de String ('...') e Variáveis.

Comandos (Cmd)

Atribuições: variavel := expressao

Condicionais: if ... then ... e if ... then ... else ...

Ciclos: while ... do ...

Funções de E/S (I/O):

read(var): Leitura de dados de entrada.

write(arg1, arg2, ...): Escrita de dados que suporta múltiplos argumentos separados por vírgula (expressões ou literais de string).

Blocos de Comandos: Comandos compostos delimitados por begin ... end.

3. Estrutura de Ficheiros do Projeto

.
├── scanner.flex      # Especificação Flex para a análise léxica em Pascal
├── parser.bison      # Especificação Bison para regras sintáticas e criação de nós da AST
├── ast.h             # Definição das estruturas da AST (Expr e Cmd) e protótotipos de funções
├── ast.c             # Funções de alocação de memória e construtores da AST
├── Makefile          # Ficheiro de automação de compilação
└── README.md         # Documentação do projeto


4. Instruções de Compilação

A compilação do projeto é automatizada através do Makefile.

Compilar o Executável

Para gerar o analisador/interpretador, basta executar na raiz do projeto:

make


Isto irá invocar o flex e o bison para gerar os ficheiros C necessários (scanner.c, parser.c, parser.h) e compilar todos os objetos até gerar o executável ./interpreter.

5. Utilização

Para executar o programa diretamente passando um ficheiro com código Pascal como argumento:

./interpreter caminho/para/programa.pas


Ou redirecionando a entrada padrão (stdin):

./interpreter < caminho/para/programa.pas


Exemplo de Entrada (programa.pas)

begin
  x := 10;
  if x > 5 then
    write('x e maior que 5', x)
  else
    write('x e pequeno');
end.
