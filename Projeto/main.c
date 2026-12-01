
#include <stdio.h>
#include <stdlib.h>
#include "ast.h"
#include "parser.h"
#include "trans.h"
#include "symtab.h"
#include "code.h"
#include "mips.h"






int main(int argc, char** argv) {
  --argc; ++argv;
  FILE *out = stdout;                      
  if (argc >= 2) {
    out = fopen(argv[1], "w");
  if (!out) { printf("'%s': could not open output file\n", argv[1]); return 1; }
    }
  if (argc != 0) {
    yyin = fopen(*argv, "r");
    if (!yyin) {
      printf("'%s': could not open file\n", *argv);
      return 1;
    }
  } //  yyin = stdin
  if (yyparse() == 0) {
      printf("AST:\n");
      print_ast(root);
      symtab_init();
      code_init();
      transDecls();
      transCmd(root);
      printf("Symbol Table:\n");
      symtab_print();
      printf("Three-Adress code:\n");
      print_code();
      gen_mips(out);
      if(out != stdout) fclose(out);
  }
  else {
      printf("Parsing failed.\n");
      return 1;
  }
  return 0;
}