
#include <stdio.h>
#include <stdlib.h>
#include "ast.h"
#include "parser.h"
#include "trans.h"
#include "symtab.h"
#include "code.h"






int main(int argc, char** argv) {
  --argc; ++argv;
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
      transCmd(root);
      print_code();
  }
  else {
      printf("Parsing failed.\n");
      return 1;
  }
  return 0;
}