// Aula 8 tem a esplicação de como fazer
#include <string.h>
#include <stdlib.h>
#include "symtab.h"

#define MAX_SYMBOLS 1024 // maximo de simnbolos na tabela


typedef struct {
  char* name;
  int   temp;
} Entry;

static Entry stack[MAX_SYMBOLS];
static int top = 0;                  // next free slot

void symtab_init(void) {                         //inicializar
  top = 0;
}

void symtab_insert(const char* name, int temp) {                 //inserir na pilha 
  stack[top].name = strdup(name);
  stack[top].temp = temp;
  top++;
}

int symtab_lookup(const char* name) {          // procurar do topo da pilha para baixo            
  for (int i = top - 1; i >= 0; i--) {   
    if (strcmp(stack[i].name, name) == 0) return stack[i].temp;
  }
  return -1;
}
