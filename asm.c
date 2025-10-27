#include "asm.h"

void generate_asm(FILE* out,
                  token* t,
                  int* n_if,
                  Stack* if_list,
                  int* n_while,
                  Stack* while_list,
                  fun* f) {
  if (t->type == LITERAL) {
    fprintf(out, "\taddi\tsp, sp, %d\n", -4);
    fprintf(out, "\tli\tt0, %d\n", t->literal_value);
    fprintf(out, "\tsw\tt0, 0(sp)\n");
  } else if (t->type == PLUS) {
    fprintf(out, "\tlw\tt0, 0(sp)\n");
    fprintf(out, "\tlw\tt1, 4(sp)\n");
    fprintf(out, "\tadd\tt0, t0, t1\n");
    fprintf(out, "\taddi\tsp, sp, %d\n", 4);
    fprintf(out, "\tsw\tt0, 0(sp)\n");
  } else if (t->type == MUL) {
    fprintf(out, "\tlw\tt0, 0(sp)\n");
    fprintf(out, "\tlw\tt1, 4(sp)\n");
    fprintf(out, "\tmul t0, t0, t1\n");
    fprintf(out, "\taddi\tsp, sp, %d\n", 4);
    fprintf(out, "\tsw\tt0, 0(sp)\n");
  } else if (t->type == MINUS) {
    fprintf(out, "\tlw\tt0, 0(sp)\n");
    fprintf(out, "\tlw\tt1, 4(sp)\n");
    fprintf(out, "\tsub\tt0, t0, t1\n");
    fprintf(out, "\taddi\tsp, sp, %d\n", 4);
    fprintf(out, "\tsw\tt0, 0(sp)\n");
  } else if (t->type == DIV) {
    fprintf(out, "\tlw\tt0, 0(sp)\n");
    fprintf(out, "\tlw\tt1, 4(sp)\n");
    fprintf(out, "\tdiv\tt0, t0, t1\n");
    fprintf(out, "\taddi\tsp, sp, %d\n", 4);
    fprintf(out, "\tsw\tt0, 0(sp)\n");
  } else if (t->type == MOD) {
    fprintf(out, "\tlw\tt0, 0(sp)\n");
    fprintf(out, "\tlw\tt1, 4(sp)\n");
    fprintf(out, "\trem\tt0, t0, t1\n");
    fprintf(out, "\taddi\tsp, sp, %d\n", 4);
    fprintf(out, "\tsw\tt0, 0(sp)\n");
  } else if (t->type == AND) {
    fprintf(out, "\tlw\tt0, 0(sp)\n");
    fprintf(out, "\tlw\tt1, 4(sp)\n");
    fprintf(out, "\tand\tt0, t0, t1\n");
    fprintf(out, "\taddi\tsp, sp, %d\n", 4);
    fprintf(out, "\tsw\tt0, 0(sp)\n");
  } else if (t->type == OR) {
    fprintf(out, "\tlw\tt0, 0(sp)\n");
    fprintf(out, "\tlw\tt1, 4(sp)\n");
    fprintf(out, "\tor\tt0, t0, t1\n");
    fprintf(out, "\taddi\tsp, sp, %d\n", 4);
    fprintf(out, "\tsw\tt0, 0(sp)\n");
  } else if (t->type == NOT) {
    fprintf(out, "\tlw\tt0, 0(sp)\n");
    fprintf(out, "\txori\tt0, t0, -1\n");
    fprintf(out, "\taddi\tsp, sp, %d\n", 4);
    fprintf(out, "\tsw\tt0, 0(sp)\n");
  } else if (t->type == LT) {
    fprintf(out, "\tlw\tt0, 0(sp)\n");
    fprintf(out, "\tlw\tt1, 4(sp)\n");
    fprintf(out, "\tslt\tt0, t0, t1\n");
    fprintf(out, "\taddi\tsp, sp, %d\n", 4);
    fprintf(out, "\tsw\tt0, 0(sp)\n");
  } else if (t->type == LE) {
    fprintf(out, "\tlw\tt0, 0(sp)\n");
    fprintf(out, "\tlw\tt1, 4(sp)\n");
    fprintf(out, "\tslt\tt0, t1, t0\n");
    fprintf(out, "\txori\tt0, t0, 1\n");
    fprintf(out, "\taddi\tsp, sp, %d\n", 4);
    fprintf(out, "\tsw\tt0, 0(sp)\n");
  } else if (t->type == EQ) {
    fprintf(out, "\tlw\tt0, 0(sp)\n");
    fprintf(out, "\tlw\tt1, 4(sp)\n");
    fprintf(out, "\txor\tt2, t1, t0\n");
    fprintf(out, "\tsltiu\tt0, t2, 1\n");
    fprintf(out, "\taddi\tsp, sp, 4\n");
    fprintf(out, "\tsw\tt0, 0(sp)\n");
  } else if (t->type == GE) {
    fprintf(out, "\tlw\tt0, 0(sp)\n");
    fprintf(out, "\tlw\tt1, 4(sp)\n");
    fprintf(out, "\tslt\tt0, t0, t1\n");
    fprintf(out, "\txori\tt0, t0, 1\n");
    fprintf(out, "\taddi\tsp, sp, %d\n", 4);
    fprintf(out, "\tsw\tt0, 0(sp)\n");
  } else if (t->type == GT) {
    fprintf(out, "\tlw\tt0, 0(sp)\n");
    fprintf(out, "\tlw\tt1, 4(sp)\n");
    fprintf(out, "\tslt\tt0, t1, t0\n");
    fprintf(out, "\taddi\tsp, sp, 4\n");
    fprintf(out, "\tsw\tt0, 0(sp)\n");
  } else if (t->type == DROP) {
    fprintf(out, "\taddi\tsp, sp, 4\n");
  } else if (t->type == DUP) {
    fprintf(out, "\tlw\tt0, 0(sp)\n");
    fprintf(out, "\taddi\tsp, sp, %d\n", -4);
    fprintf(out, "\tmv\tt1, t0\n");
    fprintf(out, "\tsw\tt1, 0(sp) \n");
  } else if (t->type == SWAP) {
    fprintf(out, "\tlw\tt0, 0(sp)\n");
    fprintf(out, "\tlw\tt1, 4(sp)\n");
    fprintf(out, "\tsw\tt1, 0(sp)\n");
    fprintf(out, "\tsw\tt0, 4(sp)\n");
  } else if (t->type == ROT) {
    fprintf(out, "\tlw\tt0, 0(sp)\n");
    fprintf(out, "\tlw\tt1, 4(sp)\n");
    fprintf(out, "\tlw\tt2, 8(sp)\n");
    fprintf(out, "\tsw\tt0, 4(sp)\n");
    fprintf(out, "\tsw\tt1, 8(sp)\n");
    fprintf(out, "\tsw\tt2, 0(sp)\n");
  } else if (t->type == IF) {
    (*n_if)++;
    push(if_list, *n_if);
    fprintf(out, ".IF%d:\n", *n_if);
    fprintf(out, "\tlw\tt0, 0(sp)\n");
    fprintf(out, "\taddi\tsp, sp, 4\n");
    fprintf(out, "\tbeqz\tt0, .ELSE%d\n", *n_if);
  } else if (t->type == ELSE) {
    int n = get_level(if_list);
    fprintf(out, "\tj\t.ENDIF%d\n", n);
    fprintf(out, ".ELSE%d:\n", n);
    if_list->was_else[if_list->level] = true;
  } else if (t->type == ENDIF) {
    int n = get_level(if_list);
    if (if_list->was_else[if_list->level]) {
      fprintf(out, ".ENDIF%d:\n", n);
    } else {
      fprintf(out, ".ELSE%d:\n", n);
    }
    pop(if_list);
  } else if (t->type == WHILE) {
    (*n_while)++;
    push(while_list, *n_while);
    fprintf(out, ".WHILE%d:\n", *n_while);
    fprintf(out, "\tlw\tt0, 0(sp)\n");
    fprintf(out, "\taddi\tsp, sp, 4\n");
    fprintf(out, "\tbeqz\tt0, .ENDWHILE%d\n", *n_while);
  } else if (t->type == ENDWHILE) {
    int n = get_level(while_list);
    fprintf(out, "\tj\t.WHILE%d\n", n);
    fprintf(out, ".ENDWHILE%d:\n", n);
    pop(while_list);
  } else if (t->type == DEFUN) {
    f->fmode = true;
  } else if (t->type == IDENT) {
    if (f->fmode) {
      fprintf(out, "\t.section .text\n");
      fprintf(out, "\t.globl %s\n", t->str);
      fprintf(out, "\t.p2align\t2\n");
      fprintf(out, "\n");
      fprintf(out, "%s:\n", t->str);
      fprintf(out, "\taddi\tsp, sp, %d\n", (-8));
      fprintf(out, "\tsw\tra, 4(sp)\n");
      fprintf(out, "\tsw\tfp, 0(sp)\n");
      fprintf(out, "\taddi\tfp, sp, 8\n");
      f->fmode = false;
    } else {
      fprintf(out, "\tcall\t%s\n", t->str);
      fprintf(out, "\taddi\tsp, sp, -4\n");
      fprintf(out, "\tsw\ta0, 0(sp)\n");
    }
  } else if (t->type == RETURN) {
    fprintf(out, "\tlw\ta0, 0(sp)\n");
    fprintf(out, "\tmv\tsp, fp\n");
    fprintf(out, "\tlw\tra, -4(fp)\n");
    fprintf(out, "\tlw\tfp, -8(fp)\n");

    fprintf(out, "\tret\n");
  } else if (t->type == GET_ARG) {
    fprintf(out, "\tmv\tt%d, a%d\n", t->arg_no - 1, t->arg_no - 1);
    fprintf(out, "\taddi\tsp, sp, %d\n", -4);
    fprintf(out, "\tsw\tt%d, 0(sp)\n", t->arg_no - 1);
  } else if (t->type == SET_ARG) {
    fprintf(out, "\tlw\ta%d, 0(sp)\n", t->arg_no - 1);
    fprintf(out, "\taddi\tsp, sp, 4\n");
  }
}
Stack* initialize() {
  Stack* new_stack = malloc(sizeof(Stack));
  if (!new_stack) {
    printf("Memory allocation failed.\n");
    exit(1);
  }
  new_stack->level = -1;
  new_stack->capacity = 5;
  new_stack->data = calloc(new_stack->capacity, sizeof(int));
  new_stack->was_else = calloc(new_stack->capacity, sizeof(bool));
  if (!new_stack->data) {
    printf("Memory allocation failed.\n");
    exit(1);
  }
  return new_stack;
}
void push(Stack* stack, int val) {
  stack->level++;
  stack->data[stack->level] = val;
  if (stack->level >= stack->capacity) {
    stack->capacity *= 2;
    stack->data = realloc(stack->data, sizeof(int) * stack->capacity);
    stack->was_else = realloc(stack->data, sizeof(bool) * stack->capacity);
    if (!stack->data) {
      printf("Memory allocation failed.\n");
      exit(1);
    }
  }
}

int get_level(Stack* stack) {
  return stack->data[stack->level];
}

void pop(Stack* stack) {
  stack->data[stack->level] = 0;
  stack->was_else[stack->level] = 0;
  stack->level--;
}

void free_stack(Stack* s) {
  free(s->was_else);
  free(s->data);
  free(s);
}
