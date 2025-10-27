#ifndef ASM_H_
#define ASM_H_

#include "./token.h"

typedef struct {
  int* data;
  int level;
  int capacity;
  bool* was_else;
} Stack;

typedef struct {
  bool fmode;
} fun;
void generate_asm(FILE* j_file,
                  token* t,
                  int* n_if,
                  Stack* if_list,
                  int* n_while,
                  Stack* while_list,
                  fun* f);

void push(Stack* stack, int val);
Stack* initialize();

int get_level(Stack* stack);

void pop(Stack* stack);

void free_stack(Stack* s);

#endif