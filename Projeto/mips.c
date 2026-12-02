
#include <stdio.h>
#include <stdlib.h>
#include "mips.h"
#include "code.h"
#include "parser.h"


static int str_index = 0;


static int reg(int t) {                                    //Returns the regist based on the temp  
    if (t < 0 || t >= 18) {                                //If the temp is outside the max number of regists in mips  
        fprintf(stderr, "Error: program too complex\n");   //Error
        exit(EXIT_FAILURE);
    }
    else {                                              
        return 8 + t;                                      //returns the regist $t0 up to $t9
    }

}


static const char *branch_op(int relop) {                                             //returns the mips intruction for the relational operations
  switch (relop) {
    case EQUAL:     return "beq";                              
    case NEQUAL:    return "bne";
    case MINOR:     return "blt";
    case MINORN:    return "ble";
    case GREATER:   return "bgt";
    case GREATERN:  return "bge";
  }
  return "?";                                                                        //If it does not fall in the cases returns ?
}


static int negate_relop(int relop) {                                                 //returns the relational operations that is oposite to it
  switch (relop) {
    case EQUAL:     return NEQUAL;
    case NEQUAL:    return EQUAL;
    case MINOR:     return GREATERN;
    case MINORN:    return GREATER;
    case GREATER:   return MINORN;
    case GREATERN:  return MINOR;
  }
  return relop;
}

/* ---------- sections ---------- */


static void gen_data(FILE *out) {                                                              //generates mips .data section
  fprintf(out, ".data\n");                                                                     //prints the .data 
  for (int k = 0; k < code.count; k++) {                                                       //Goes though the three-adress code 
    const Instr *i = &code.items[k];                                                           //Grabs a code instruction 
    if (i->op == I_WRITE_STR) {                                                                //If the operation is writing strings
      fprintf(out, "str%d: .asciiz \"", str_index++);                                          //print the number of the string and the .asciiz
      for (const char *p = i->str; *p; p++) {                                                  //Goes though the string and prints it after the .asciiz
        if (*p == '"' || *p == '\\') fputc('\\', out);
        fputc(*p, out);
        }
      fprintf(out, "\"\n");                                                                      
    }
  }
}


static void gen_cond(FILE *out, const Instr *i, const Instr *next) {                                         //generates mips conditions
  if (next && next->op == I_LABEL && next->a1 == i->lf) {                                                    //Checks the next instruction to see if it is the false label
    fprintf(out, "  %s $%d, $%d, L%d\n", branch_op(i->binop), reg(i->a1), reg(i->a2), i->lt);                //Prints the branch operation
  }
  else if (next && next->op == I_LABEL && next->a1 == i->lt) {                                               //Checks the next instruction to see if it is the true label
    fprintf(out, "  %s $%d, $%d, L%d\n", branch_op(negate_relop(i->binop)), reg(i->a1), reg(i->a2), i->lf);  //Prints the branch operation that is oposite to it
  }
  else {                                                                                                     //If neither lt nor lf is the next label, so branch to lt and then jump to lf
    fprintf(out, "  %s $%d, $%d, L%d\n", branch_op(i->binop), reg(i->a1), reg(i->a2), i->lt);                //prints the branch intruction
    fprintf(out, "  j L%d\n", i->lf);                                                                        //jumps to the false label
  }
}

// One three-address instruction -> MIPS
static void gen_instr(FILE *out, const Instr *i, const Instr *next) {                                        //generates mips instructions 
  switch (i->op) {
    case I_MOVE:      fprintf(out, "  move $%d, $%d\n", reg(i->a1), reg(i->a2)); break;                      //If the move operation prints move reg1 reg2
    case I_MOVEI:     fprintf(out, "  li $%d, %d\n", reg(i->a1), i->imm); break;                             //If the movei operation prints li reg1, imm
    case I_OP:                                                                                               //If the op operation 
    {
      if (i->binop == PLUS) {                                                                                //If Plus prints add reg1 reg2 reg3
        fprintf(out, "  add $%d, $%d, $%d\n", reg(i->a1), reg(i->a2), reg(i->a3));    
      }              
      else if (i->binop == MINUS) {                                                                          //If Minus prints sub reg1 reg2 reg3
        fprintf(out, "  sub $%d, $%d, $%d\n", reg(i->a1), reg(i->a2), reg(i->a3));
      }
      else if (i->binop == MULT) {                                                                           //If Mult prints mul reg1 reg2 reg3
        fprintf(out, "  mul $%d, $%d, $%d\n", reg(i->a1), reg(i->a2), reg(i->a3));
      }
      else if (i->binop == DIV || i->binop == DIVIDE) {                                                     //If Div or / prints div reg2 reg3; mflo reg1 (because we only have Integers, div and divide give the same anser)
        fprintf(out, "  div $%d, $%d\n", reg(i->a2), reg(i->a3));
        fprintf(out, "  mflo $%d\n", reg(i->a1));
      }
      else if (i->binop == MOD) {                                                                           //If Mod prints div reg2 reg3; mfhi reg1
        fprintf(out, "  div $%d, $%d\n", reg(i->a2), reg(i->a3));
        fprintf(out, "  mfhi $%d\n", reg(i->a1));
      }
      break;
    } 
    case I_LABEL:     fprintf(out, "L%d:\n", i->a1); break;                                                //If it is a Label prints L a1
    case I_JUMP:      fprintf(out, "  j L%d\n", i->a1); break;                                             //If it is a Jump prints j a1
    case I_COND:      gen_cond(out, i, next); break;                                                       //If it is a Condition calls the gen_cond function
    case I_READ:      fprintf(out, "  li $v0, 5\n  syscall\n  move $%d, $v0\n", reg(i->a1)); break;        //If it is a Read prints li $v0, 5; syscall; move reg1, $v0
    case I_WRITE_INT: fprintf(out, "  move $a0, $%d\n  li $v0, 1\n  syscall\n", reg(i->a1)); break;        //If it is a Write integer prints move $a0, reg1;  li $v0, 1; syscall
    case I_WRITE_STR: fprintf(out, "  la $a0, str%d\n  li $v0, 4\n  syscall\n", str_index++); break;       //If it is a Write string prints la $a0, str;  li $v0, 4;  syscall
  }
}




void gen_mips(FILE *out) {                                                                                //Generates the mips code
  gen_data(out);                                                                                          //Generates the data using the gen_data function

  fprintf(out, "\n.text\n.globl main\nmain:\n");                                                          //prints the main:
  str_index = 0 ;                                                                                         //Resets string counter                                                                                    
  for (int k = 0; k < code.count; k++) {                                                                  //Goes though the three-adreess code
    const Instr *next = (k + 1 < code.count) ? &code.items[k + 1] : NULL;                                 //Gets the next instruction
    gen_instr(out, &code.items[k], next);                                                                 //Tnaslate the current instruction usint gen_instr
  }

  fprintf(out, "  li $v0, 10\n  syscall\n");                                                              //Prints the exit syscall
}