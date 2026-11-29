
#include <stdio.h>
#include <stdlib.h>
#include "mips.h"
#include "code.h"
#include "parser.h"


static int str_index = 0;


static int reg(int t) {
    if (t < 0 || t >= 18) {
        fprintf(stderr, "Error: program too complex\n");
        exit(EXIT_FAILURE);
    }
    else {
        return 8 + t;
    }

}


// Branch mnemonic for a relational operator: "beq", "bne", "blt", "ble", "bgt", "bge"
static const char *branch_op(int relop) {
  switch (relop) {
    case EQUAL:     return "beq";
    case NEQUAL:    return "bne";
    case MINOR:     return "blt";
    case MINORN:    return "ble";
    case GREATER:   return "bgt";
    case GREATERN:  return "bge";
  }
  return "?";
}

// The opposite relational operator (EQUAL <-> NEQUAL, MINOR <-> GREATERN, GREATER <-> MINORN)
static int negate_relop(int relop) {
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

// .data section: one ".asciiz" line per I_WRITE_STR, in order
static void gen_data(FILE *out) {
  fprintf(out, ".data\n");
  for (int k = 0; k < code.count; k++) {
    const Instr *i = &code.items[k];
    if (i->op == I_WRITE_STR) {
      fprintf(out, "str%d: .asciiz \"%s\"\n", str_index++, i->str);
      for (const char *p = i->str; *p; p++) {
        if (*p == '"' || *p == '\\') fputc('\\', out);
        fputc(*p, out);
        }
      fprintf(out, "\"\n");
    }
  }
}

// COND a relop b lt lf. 'next' is the instruction right after it (or NULL)
static void gen_cond(FILE *out, const Instr *i, const Instr *next) {
  if (next && next->op == I_LABEL && next->a1 == i->lf) {
    fprintf(out, "  %s $%d, $%d, L%d\n", branch_op(i->binop), reg(i->a1), reg(i->a2), i->lt);
  }
  else if (next && next->op == I_LABEL && next->a1 == i->lt) {
    fprintf(out, "  %s $%d, $%d, L%d\n", branch_op(negate_relop(i->binop)), reg(i->a1), reg(i->a2), i->lf);
  }
  else {
    fprintf(out, "  %s $%d, $%d, L%d\n", branch_op(i->binop), reg(i->a1), reg(i->a2), i->lt);
    fprintf(out, "  j L%d\n", i->lf);
  }
}

// One three-address instruction -> MIPS
static void gen_instr(FILE *out, const Instr *i, const Instr *next) {
  switch (i->op) {
    case I_MOVE:      fprintf(out, "  move $%d, $%d\n", reg(i->a1), reg(i->a2)); break;
    case I_MOVEI:     fprintf(out, "  li $%d, %d\n", reg(i->a1), i->imm); break;
    case I_OP:        
    {
      if (i->binop == PLUS) {
        fprintf(out, "  add $%d, $%d, $%d\n", reg(i->a1), reg(i->a2), reg(i->a3));
      }
      else if (i->binop == MINUS) {
        fprintf(out, "  sub $%d, $%d, $%d\n", reg(i->a1), reg(i->a2), reg(i->a3));
      }
      else if (i->binop == MULT) {
        fprintf(out, "  mul $%d, $%d, $%d\n", reg(i->a1), reg(i->a2), reg(i->a3));
      }
      else if (i->binop == DIV || i->binop == DIVIDE) {
        fprintf(out, "  div $%d, $%d\n", reg(i->a2), reg(i->a3));
        fprintf(out, "  mflo $%d\n", reg(i->a1));
      }
      else if (i->binop == MOD) {
        fprintf(out, "  div $%d, $%d\n", reg(i->a2), reg(i->a3));
        fprintf(out, "  mfhi $%d\n", reg(i->a1));
      }
      break;
    } 
    case I_LABEL:     fprintf(out, "L%d:\n", i->a1); break;
    case I_JUMP:      fprintf(out, "  j L%d\n", i->a1); break;
    case I_COND:      gen_cond(out, i, next); break;
    case I_READ:      fprintf(out, "  li $v0, 5\n  syscall\n  move $%d, $v0\n", reg(i->a1)); break;
    case I_WRITE_INT: fprintf(out, "  move $a0, $%d\n  li $v0, 1\n  syscall\n", reg(i->a1)); break;
    case I_WRITE_STR: fprintf(out, "  la $a0, str%d\n  li $v0, 4\n  syscall\n", str_index++); break;
  }
}

/* ---------- entry point ---------- */

void gen_mips(FILE *out) {
  gen_data(out);

  fprintf(out, "\n.text\n.globl main\nmain:\n");
  str_index = 0;
  for (int k = 0; k < code.count; k++) {
    const Instr *next = (k + 1 < code.count) ? &code.items[k + 1] : NULL;
    gen_instr(out, &code.items[k], next);
  }

  // exit syscall
  fprintf(out, "  li $v0, 10\n  syscall\n");
}