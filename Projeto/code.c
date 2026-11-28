// Three-address code: instruction list, emit helpers and printer.

#include <stdio.h>
#include <stdlib.h>
#include "code.h"
// #include "parser.h"   // TODO: needed in print_instr if you use op_name()

InstrList code = { NULL, 0, 0 };

static int temp_count  = 0;
static int label_count = 0;

void code_init(void) {
  // TODO: free/reset 'code' (items = NULL, count = 0, capacity = 0)
  //       and reset temp_count / label_count to 0
}

int newTemp(void) {
  // TODO: return a fresh temp number (see Aula 11)
  return -1;
}

int newLabel(void) {
  // TODO: return a fresh label number
  return -1;
}

// Appends one instruction to 'code', growing the array when full.
static void emit(Instr i) {
  // TODO: if count == capacity -> realloc (e.g. double the capacity,
  //       start at something like 64); then items[count++] = i;
}

/* ---------- emit helpers (one per instruction shape) ---------- */

void emit_move(int dest, int src) {
  Instr i = {0};
  i.op = I_MOVE; i.a1 = dest; i.a2 = src;
  emit(i);
}

void emit_movei(int dest, int n) {
  Instr i = {0};
  i.op = I_MOVEI; i.a1 = dest; i.imm = n;
  emit(i);
}

void emit_op(int binop, int dest, int a, int b) {
  Instr i = {0};
  i.op = I_OP; i.binop = binop; i.a1 = dest; i.a2 = a; i.a3 = b;
  emit(i);
}

void emit_label(int l) {
  Instr i = {0};
  i.op = I_LABEL; i.a1 = l;
  emit(i);
}

void emit_jump(int l) {
  Instr i = {0};
  i.op = I_JUMP; i.a1 = l;
  emit(i);
}

void emit_cond(int a, int relop, int b, int lt, int lf) {
  Instr i = {0};
  i.op = I_COND; i.a1 = a; i.binop = relop; i.a2 = b; i.lt = lt; i.lf = lf;
  emit(i);
}

void emit_read(int dest) {
  Instr i = {0};
  i.op = I_READ; i.a1 = dest;
  emit(i);
}

void emit_write_int(int a) {
  Instr i = {0};
  i.op = I_WRITE_INT; i.a1 = a;
  emit(i);
}

void emit_write_str(const char *s) {
  Instr i = {0};
  i.op = I_WRITE_STR; i.str = (char*) s;   // TODO (optional): strdup it
  emit(i);
}

/* ---------- printing ---------- */

void print_instr(const Instr *i) {
  switch (i->op) {
    case I_MOVE:      /* TODO: t%d := t%d            */ break;
    case I_MOVEI:     /* TODO: t%d := %d             */ break;
    case I_OP:        /* TODO: t%d := t%d <op> t%d   */ break;
    case I_LABEL:     /* TODO: LABEL L%d             */ break;
    case I_JUMP:      /* TODO: JUMP L%d              */ break;
    case I_COND:      /* TODO: COND t%d <rel> t%d L%d L%d */ break;
    case I_READ:      /* TODO: READ t%d              */ break;
    case I_WRITE_INT: /* TODO: WRITE t%d             */ break;
    case I_WRITE_STR: /* TODO: WRITE "%s"            */ break;
  }
}

void print_code(void) {
  // TODO: loop over code.items and call print_instr on each
}
