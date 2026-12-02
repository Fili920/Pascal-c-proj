# Compilador para um subconjunto de Pascal

Trabalho Prático de **Compiladores** — DCC-FCUP, 2026/2027.

Compilador escrito em C, com Flex e Bison, para um subconjunto da linguagem Pascal. Lê um programa Pascal e produz, por esta ordem:

1. a **árvore de sintaxe abstrata** (AST);
2. a **tabela de símbolos** (variáveis, temporários e tipos);
3. o **código intermédio** de três endereços (*three-address code*);
4. o **código MIPS** (`.asm`), que corre no simulador 

A verificação de tipos é feita durante a tradução para código intermédio.

---

## 1. Linguagem suportada
### Estrutura de um programa
Um programa é uma secção var opcional, seguida de um bloco begin ... end terminado por ponto.

### Tipos
- **int** — números inteiros;
- **bool** — valores lógicos (true, false), representados por 1 e 0.

As variáveis declaradas em var são inicializadas a 0 no início do programa. Declarar o mesmo nome duas vezes é um erro.

Também é possível usar variáveis sem as declarar: ficam definidas na primeira atribuição (com o tipo da expressão atribuída) ou no primeiro read (tipo integer). Usar uma variável antes de ela estar definida é um erro de compilação.

### Expressões

- **Aritméticas:** `+`, `-`, `*`, `/`, `div`, `mod` e menos unário.
- **Relacionais:** `=`, `<>`, `>`, `<`, `>=`, `<=`.
- **Booleanas:** `and`, `or`, `not`, `true`, `false`.
- **Literais e variáveis:** inteiros e identificadores. As strings (`'...'`) só podem aparecer dentro de `write`.

Como só existe o tipo integer, / faz divisão inteira (tal como div).

### Comandos

- Atribuição: `x := expressao`
- Condicional: `if ... then ...` e `if ... then ... else ...`
- Ciclo: `while ... do ...`
- Entrada: `read(x)`
- Saída: `write(a, b, ...)`, com expressões e strings separadas por vírgula
- Bloco: `begin ... end`

O scanner ignora maiúsculas/minúsculas (`%option caseless`, e os identificadores são guardados em minúsculas) e aceita comentários `{ ... }` e `(* ... *)`.

---

## 2. Organização do código

Todo o código está em `Projeto/`.

| Ficheiro | Papel |
|----------|-------|
| `scanner.flex` | Análise léxica (tokens, comentários, contagem de linhas) |
| `parser.bison` | Gramática, precedências e construção da AST |
| `ast.h`, `ast.c` | Estruturas `Expr` e `Cmd`, construtores e `print_ast` |
| `symtab.h`, `symtab.c` | Tabela de símbolos |
| `typecheck.h`, `typecheck.c` | Verificação de tipos de expressões |
| `code.h`, `code.c` | Lista de instruções de três endereços, temporários, etiquetas e impressão |
| `trans.h`, `trans.c` | Tradução da AST para código intermédio (com verificação de tipos dos comandos) |
| `mips.h`, `mips.c` | Geração de código MIPS a partir do código intermédio |
| `main.c` | Programa principal |
| `Makefile` | Compilação |
| `Examples/` | Programas Pascal de teste |


## 3. Tabela de símbolos e typecheck (`symtab.c`, `typecheck.c`)

Associa o nome de cada variável ao temporário que guarda o seu valor e ao seu tipo (TY_INT, TY_BOOL ou TY_STRING).

- É uma pilha de entradas `(nome, temp, tipo)`, com uma pilha de âmbitos por cima.
- `symtab_insert` insere um símbolo, ou atualiza-o se já existir no âmbito atual.
- `symtab_lookup` procura do topo para a base e devolve o temporário, ou `-1` se o símbolo não existe.
- `symtab_lookup_type` devolve o tipo do símbolo, ou -1 se não existe.
- `symtab_open_scope` e `symtab_close_scope` abrem e fecham âmbitos. O tradutor atual trabalha com um único âmbito.
- `symtab_print` imprime a tabela.

transDecls insere as variáveis declaradas (cada uma com um temporário novo) e emite a sua inicialização a 0.

A função `typeOf` percorre a expressão e sintetiza o seu tipo a partir dos tipos das sub-expressões. O ambiente é a tabela de símbolos.

A verificação dos comandos é feita em `transCmd`, antes de gerar código para cada um.
---

## 4. Código intermédio (`code.c`, `trans.c`)

O código é uma lista (`InstrList`) de instruções `Instr`. Os valores são **temporários** `t0, t1, ...` e as etiquetas são `L0, L1, ...`.

| Instrução | Significado |
|-----------|-------------|
| `t1 := t2` | cópia |
| `t1 := 5` | constante |
| `t1 := t2 op t3` | operação aritmética (`+ - * / div mod`) |
| `LABEL L1` | definição de etiqueta |
| `JUMP L1` | salto incondicional |
| `COND t1 relop t2 Lt Lf` | se `t1 relop t2` salta para `Lt`, senão para `Lf` |
| `READ t1` | lê um inteiro para `t1` |
| `WRITE t1` | escreve o inteiro `t1` |
| `WRITE "texto"` | escreve uma string |


### Temporários
- Cada variável (declarada ou definida por atribuição/read) ocupa um temporário permanente.
- As sub-expressões usam temporários que são libertados com popTemp assim que deixam de ser precisos. 

### Tradução (`trans.c`)

- `transExpr(e, dest)` traduz uma expressão para o temporário `dest`. Operandos usam temporários novos, libertados com `popTemp`. O menos unário é `0 - x`.
- `transCond(e, Lt, Lf)` traduz condições com **avaliação em curto-circuito**: `and`, `or` e `not` são feitos com etiquetas, sem calcular booleanos. Uma expressão não relacional é comparada com 0.
- Uma expressão relacional ou lógica usada como valor (por exemplo `b := x > 3`) produz 1 ou 0 através de `transCond`.
- `transCmd(c)` traduz comandos. `if`, `if/else` e `while` usam etiquetas e `COND`. `write` traduz cada argumento por ordem.

---

## 5. Código MIPS (`mips.c`)

`gen_mips` percorre a lista de instruções e escreve o ficheiro `.asm`.

- **Registos:** o temporário `tN` fica no registo `$(8+N)`, ou seja `$t0` a `$t7`, `$s0` a `$s7`, `$t8` e `$t9`. Há **18** temporários disponíveis partilhados entre variáveis e temporários de expressões. Se forem precisos mais, o compilador termina com `program too complex`.
- **Dados:** cada string de `write` vira `strN: .asciiz "..."` na secção `.data`.
- **Aritmética:** `add`, `sub` e `mul`. `div` e `/` usam `div` seguido de `mflo`, e `mod` usa `div` seguido de `mfhi`.
- **Condições:** `COND` vira um salto condicional (`beq`, `bne`, `blt`, `ble`, `bgt`, `bge`). Se a etiqueta seguinte for `Lf`, só se emite um salto. Se for `Lt`, usa-se o salto com a relação negada. Nos outros casos há salto condicional mais `j`.
- **Entrada e saída:** `syscall` 5 (ler inteiro), 1 (escrever inteiro), 4 (escrever string) e 10 (terminar).

---

## 6. Compilação e utilização

Requisitos: `gcc`, `flex`, `bison` e `make`.

```bash
cd Projeto
make
```

O `make` gera `scanner.c`, `parser.c` e `parser.h` e produz o executável `./compiler`. Para limpar: `make clean`.

```bash
./compiler programa.pas saida.asm
```

- O primeiro argumento é o programa Pascal. Sem argumentos, lê do `stdin`.
- O segundo argumento é o ficheiro `.asm`. Sem ele, o MIPS é escrito no `stdout`, a seguir à AST e ao código intermédio.
- No `stdout` aparecem sempre a AST (`AST:`) e o código de três endereços (`Three-Adress code:`).
- Se o *parsing* falha, o programa escreve `Parsing failed.` e termina com código 1.


Testar no MARS

1. Gerar o `.asm` como acima.
2. Abrir o MARS: `java -jar Mars.jar`.
3. Abrir o ficheiro `.asm` e fazer *Assemble*.
4. Fazer *Run*. A saída e a entrada do programa aparecem na janela *Run I/O*.
