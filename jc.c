#include "asm.h"
#include "token.h"

int main(int argc, char** argv) {
  FILE* j_file = fopen(argv[1], "r");
  int l = strlen(argv[1]);
  char o[l];
  strncpy(o, argv[1], l);
  o[l] = '\0';
  if (o[strlen(o) - 1] == 'j') {
    o[strlen(o) - 1] = 's';
  } else {
    fprintf(stderr, "Error: File extension is not '.j'\n");
    fclose(j_file);
    return 1;
  }
  FILE* doc = fopen(o, "w");
  token output = {
      .type = BAD_TOKEN, .literal_value = 0, .arg_no = 0, .str = ""};
  Stack* if_list = initialize();
  Stack* while_list = initialize();
  int* n_if = malloc(4);
  int* n_while = malloc(4);
  *n_if = 0;
  *n_while = 0;
  fun f = {0};
  while (next_token(j_file, &output)) {
    generate_asm(doc, &output, n_if, if_list, n_while, while_list, &f);
  }
  free_stack(if_list);
  free_stack(while_list);
  free(n_if);
  free(n_while);

  return EXIT_SUCCESS;
}