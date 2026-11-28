#pragma once
#ifndef __code_h__
#define __code_h__

// Three-address code (Aula 10/11).
// Temps and labels are plain ints: printed as "t<N>" and "L<N>".

typedef enum {
  I_MOVE,       // a1 := a2
  I_MOVEI,      // a1 := imm
  I_OP,         // a1 := a2 binop a3        (binop = PLUS, MINUS, MULT, ...)
  I_LABEL,      // LABEL a1
  I_JUMP,       // JUMP a1
  I_COND,       // COND a1 binop a2 lt lf   (binop = EQUAL, MINOR, ...)
  I_READ,       // READ a1                  (our addition)
  I_WRITE_INT,  // WRITE a1                 (our addition)
  I_WRITE_STR   // WRITE str                (our addition)
} Opcode;

typedef struct {
  Opcode op;
  int binop;     // token code from parser.h (only for I_OP / I_COND)
  int a1, a2, a3;
  int imm;       // constant for I_MOVEI
  int lt, lf;    // true / false labels for I_COND
  char *str;     // text for I_WRITE_STR
} Instr;

typedef struct {
  Instr *items;
  int count;
  int capacity;
} InstrList;

extern InstrList code;   // the list the generator appends to

void code_init(void);    // reset list and the temp/label counters

int  newTemp(void);
int  newLabel(void);

// One emit helper per instruction shape
void emit_move(int dest, int src);
void emit_movei(int dest, int n);
void emit_op(int binop, int dest, int a, int b);
void emit_label(int l);
void emit_jump(int l);
void emit_cond(int a, int relop, int b, int lt, int lf);
void emit_read(int dest);
void emit_write_int(int a);
void emit_write_str(const char *s);

// Printing
void print_instr(const Instr *i);
void print_code(void);

#endif
