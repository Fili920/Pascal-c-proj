#pragma once
#ifndef __sym_table_h__
#define __sym_table_h__

typedef enum {
    TY_INT,
    TY_BOOL,
    TY_STRING
} Type;


void symtab_init(void);                                    // inicial tabela vazia
void symtab_insert(const char* name, int temp,Type type);  // Inserir um novo simbolo na tabela
int  symtab_lookup(const char* name);                      // procurar um simbolo na tabela, retorna -1 se nao encontrado
int  symtab_lookup_type(const char* name);
void symtab_print(void);
void symtab_free(void);

#endif