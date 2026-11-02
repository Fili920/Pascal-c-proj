Trabalho Prático de Compiladores - Parte 1: Analisador Léxico, Sintático e Gerador de AST

1. Visão Geral do Projeto

Este projeto implementa a primeira fase de um compilador para um subconjunto da linguagem de programação Pascal. É constituído pelas seguintes componentes:

Análise Léxica (Scanner): Desenvolvida em Flex, é responsável por transformar os caracteres de entrada em tokens é case-insensitivity, tratar comentários multilinha ({ ... } e (* ... *)) e faz a conversão para tokens.

Análise Sintática (Parser): Desenvolvida em Bison, implementa regras gramaticais para validar a sintaxe da linguagem, aplicar precedências e associatividades de operadores, e resolver ambiguidades (associatividade esquerda) .

Árvore de Sintaxe Abstrata (AST): Construída durante a análise sintática, (Expr e Cmd) definidas no ficheiro ast.h e instanciadas pelas funções auxiliares em ast.c.

2. Subconjunto de Pascal Suportado

Expressões (Expr)

Operações Aritméticas: Adição (+), Subtracção (-), Multiplicação (*), Divisão real (/), Divisão inteira (div), Módulo (mod) e Menos unário (-).

Operações Lógicas: and, or, not, true e false.

Expressões Booleanas: Igualdade (=), Desigualdade (<>), Maior (>), Menor (<), Maior ou Igual (>=) e Menor ou Igual (<=).

Identificadores: Inteiros, String ('...'), Variáveis (ID) e Comandos (Cmd)

Atribuições: variavel := expressao

Condicionais: if ... then ... e if ... then ... else ...

Ciclos: while ... do ...

Funções de I/O: read(var) e write(arg1, arg2, ...).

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