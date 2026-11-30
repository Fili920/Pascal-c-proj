
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "symtab.h"

#define MAX_SCOPES 256
#define MAX_SYMBOLS 1024

typedef struct {
    char *name;
    int temp;
    Type type;
} Entry;

static Entry stack[MAX_SYMBOLS];
static int top = 0;

static int scope_stack[MAX_SCOPES];
static int scope_top = 0;


// Inicializar a tabela
void symtab_init(void) {
    symtab_free();
}


// Inserir um símbolo
void symtab_insert(const char *name, int temp,Type type) {
    int scope_start = 0;

    if (scope_top > 0)
        scope_start = scope_stack[scope_top - 1];

    // Atualizar se já existir neste âmbito
    for (int i = top - 1; i >= scope_start; i--) {
        if (strcmp(stack[i].name, name) == 0) {
            stack[i].temp = temp;
            return;
        }
    }

    if (top >= MAX_SYMBOLS) {
        fprintf(stderr, "Error: symbol table is full\n");
        return;
    }

    char *copy = malloc(strlen(name) + 1);

    if (copy == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    strcpy(copy, name);

    stack[top].name = copy;
    stack[top].temp = temp;
    stack[top].type = type;
    top++;
}


// Procurar um símbolo
int symtab_lookup(const char *name) {
    for (int i = top - 1; i >= 0; i--) {
        if (strcmp(stack[i].name, name) == 0)
            return stack[i].temp;
    }

    return -1;
}

int symtab_lookup_type(const char *name) {
    for (int i = top - 1; i >= 0; i--) {
        if (strcmp(stack[i].name, name) == 0)
            return stack[i].type;
    }

    return -1;
}


// Abrir um novo âmbito
void symtab_open_scope(void) {
    if (scope_top >= MAX_SCOPES) {
        fprintf(stderr, "Error: too many scopes\n");
        return;
    }

    scope_stack[scope_top++] = top;
}


// Fechar o âmbito atual
void symtab_close_scope(void) {
    if (scope_top == 0) {
        fprintf(stderr, "Error: no scope to close\n");
        return;
    }

    int saved_top = scope_stack[--scope_top];

    while (top > saved_top) {
        free(stack[top - 1].name);
        stack[top - 1].name = NULL;
        top--;
    }
}


// Imprimir a tabela
void symtab_print(void) {
    printf("\n--- SYMBOL TABLE ---\n");
    printf("%-15s %-10s %-10s\n", "VARIABLE", "TEMP","TYPE");
    for (int i = 0; i < top; i++) {
        printf("%-15s %-10d %-10d\n",
               stack[i].name,
               stack[i].temp,
               stack[i].type);
    }
    printf("--------------------\n");
}


// Libertar memória
void symtab_free(void) {
    while (top > 0) {
        free(stack[top - 1].name);
        stack[top - 1].name = NULL;
        top--;
    }

    scope_top = 0;
}
