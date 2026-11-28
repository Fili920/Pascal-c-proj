
void symtab_init(void);                          // inicial tabela vazia
void symtab_insert(const char* name, int temp);  // Inserir um novo simbolo na tabela
int  symtab_lookup(const char* name);            // procurar um simbolo na tabela, retorna -1 se nao encontrado
void symtab_open_scope(void);
void symtab_close_scope(void);
void symtab_print(void);
void symtab_free(void);
