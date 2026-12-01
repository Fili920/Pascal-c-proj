

#include <stdio.h>
#include <stdlib.h>
#include "code.h"
#include "ast.h" 


InstrList code = { NULL, 0, 0 };            //Starting list of instructions

static int temp_count  = 0;                 //Number of temporaries used so far
static int label_count = 0;                 //Number of labels used so far

void code_init(void) {
  free(code.items);                         //Free previous list of instructions
  code = (InstrList){NULL, 0, 0};           //reset list of instructions
  temp_count = 0;                           //reset number of temporaries used so far
  label_count = 0;                          //reset number of labels used so far
}

int newTemp(void) {      
  int new_Temp = temp_count;               //Get the next temporary number
  temp_count++;                            //Increment the count of temporaries used so far
  return new_Temp;                        
}

void popTemp(int k) {       
  temp_count -= k;                        //s\ubtract k from the count of temporaries used so far
} 

int newLabel(void) {
  int new_Label = label_count;           //Get the next label number
  label_count++;                         //Increment the count of labels used so far
  return new_Label;
}

// Appends one instruction to 'code', growing the array when full.
static void emit(Instr i) {
  if (code.count == code.capacity) {
    if (code.capacity == 0) {
      code.capacity = 64;                                           //Initial capacity
    } else {
      code.capacity *= 2;                                           //Double the capacity
    }
    code.items = realloc(code.items,code.capacity * sizeof(Instr)); //Grow the array
  }
  code.items[code.count++] = i;                                     //Append the instruction
}


void emit_move(int dest, int src) {
  Instr i = {0};                                                    //Initialize new instruction
  i.op = I_MOVE; i.a1 = dest; i.a2 = src;                           //Set the operation and operands
  emit(i);                                                         
}

void emit_movei(int dest, int n) {
  Instr i = {0};                                                   //Initialize new instruction
  i.op = I_MOVEI; i.a1 = dest; i.imm = n;                          //Set the operation and operands
  emit(i);
}

void emit_op(int binop, int dest, int a, int b) {
  Instr i = {0};                                                  //Initialize new instruction
  i.op = I_OP; i.binop = binop; i.a1 = dest; i.a2 = a; i.a3 = b;  //Set the operation and operands
  emit(i);
}

void emit_label(int l) {
  Instr i = {0};                                                  //Initialize new instruction
  i.op = I_LABEL; i.a1 = l;                                       //Set the operation and operands
  emit(i);
}

void emit_jump(int l) {
  Instr i = {0};                                                  //Initialize new instruction
  i.op = I_JUMP; i.a1 = l;                                        //Set the operation and operands
  emit(i);
}

void emit_cond(int a, int relop, int b, int lt, int lf) {
  Instr i = {0};                                                           //Initialize new instruction
  i.op = I_COND; i.a1 = a; i.binop = relop; i.a2 = b; i.lt = lt; i.lf = lf;//Set the operation and operands
  emit(i);
}

void emit_read(int dest) {
  Instr i = {0};                                                           //Initialize new instruction
  i.op = I_READ; i.a1 = dest;                                              //Set the operation and operands                
  emit(i);
}

void emit_write_int(int a) {
  Instr i = {0};                                                           //Initialize new instruction
  i.op = I_WRITE_INT; i.a1 = a;                                            //Set the operation and operands
  emit(i);
}

void emit_write_str(const char *s) {
  Instr i = {0};                                                           //Initialize new instruction
  i.op = I_WRITE_STR; i.str = (char*) s;                                   //Set the operation and operands
  emit(i);
}

/* ---------- Instruction printing ---------- */

void print_instr(const Instr *i) {
  switch (i->op) {
    case I_MOVE:      printf("t%d := t%d", i->a1, i->a2); break;                                               //move intruction print
    case I_MOVEI:     printf("t%d := %d", i->a1, i->imm); break;                                               //move immediate instruction print
    case I_OP:        printf("t%d := t%d %s t%d", i->a1, i->a2, op_name(i->binop), i->a3); break;              //operation instruction print
    case I_LABEL:     printf("LABEL L%d", i->a1); break;                                                       //label instruction print
    case I_JUMP:      printf("JUMP L%d", i->a1); break;                                                        //jump instruction print
    case I_COND:      printf("COND t%d %s t%d L%d L%d", i->a1, op_name(i->binop), i->a2, i->lt, i->lf); break; //conditional instruction print
    case I_READ:      printf("READ t%d", i->a1); break;                                                        //read instruction print
    case I_WRITE_INT: printf("WRITE t%d", i->a1); break;                                                       //write integer intruction print
    case I_WRITE_STR: printf("WRITE %s", i->str); break;                                                       //write string instruction print
  }
}

void print_code(void) {
  for (int i = 0; i < code.count; i++) {                                                                      //Print each instruction in the code list              
    print_instr(&code.items[i]);
    printf("\n");
  }
}

