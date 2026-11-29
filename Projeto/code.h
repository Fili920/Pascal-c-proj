#pragma once
#ifndef __code_h__
#define __code_h__


typedef enum {
  I_MOVE,                // a1 := a2
  I_MOVEI,               // a1 := imm
  I_OP,                  // a1 := a2 binop a3        
  I_LABEL,               // LABEL a1
  I_JUMP,                // JUMP a1
  I_COND,                // COND a1 binop a2 lt lf   
  I_READ,                // READ a1                  
  I_WRITE_INT,           // WRITE a1                 
  I_WRITE_STR            // WRITE str                
} Opcode;

typedef struct {
  Opcode op;
  int binop;             // I_OP / I_COND
  int a1, a2, a3;        // I_MOVE, I_OP, I_COND, I_READ, I_WRITE_INT
  int imm;               // I_MOVEI
  int lt, lf;            // I_COND
  char *str;             // I_WRITE_STR
} Instr;                

typedef struct {
  Instr *items;
  int count;
  int capacity;
} InstrList;        

extern InstrList code;   // the list the generator appends to

void code_init(void);    // reset list and the temp/label counters

int  newTemp(void);      // returns a new temporary number
void popTemp(int k);     // removes k temporaries from the top of the stack
int  newLabel(void);     // returns a new label number

// One emit helper per instruction shape
void emit_move(int dest, int src);                       // dest := src
void emit_movei(int dest, int n);                        // dest := n
void emit_op(int binop, int dest, int a, int b);         // dest := a binop b
void emit_label(int l);                                  // LABEL l
void emit_jump(int l);                                   // JUMP l
void emit_cond(int a, int relop, int b, int lt, int lf); // if a relop b then goto lt else goto lf
void emit_read(int dest);                                // dest := read()
void emit_write_int(int a);                              // write a
void emit_write_str(const char *s);                      // write s

// Printing
void print_instr(const Instr *i);                        // prints a single instruction
void print_code(void);                                   // prints the three-address code

#endif
