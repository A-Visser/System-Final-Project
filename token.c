#include "./token.h"

int line_number;

bool next_token(FILE* j_file, token* output) {
  if (j_file == NULL) {
    perror("File is not open");
    return false;
  }
  line_number = 1;
  int ch;
  ch = fgetc(j_file);

  while (is_whitespace(&ch) || ch == EOF || ch == ';') {
    if (ch == EOF) {
      return false;
    } else if (ch == '\n') {
      line_number++;
    } else if (ch == ';') {
      move_to_next_line(j_file);
    }
    ch = fgetc(j_file);
  }

  output->str[0] = ch;
  ch = fgetc(j_file);
  int index = 1;

  while (!is_whitespace(&ch) && ch != EOF && ch != ';') {
    output->str[index] = ch;
    index++;
    ch = fgetc(j_file);
  }
  if (ch == EOF) {
    fseek(j_file, 0, SEEK_END);
  } else {
    fseek(j_file, -1, SEEK_CUR);
  }
  output->str[index] = '\0';
  process(output, output->str);

  return true;
}

void move_to_next_line(FILE* file) {
  if (file == NULL) {
    perror("File is not open");
    return;
  }
  int ch;
  while ((ch = fgetc(file)) != EOF) {
    if (ch == '\n') {
      line_number++;
      break;
    }
  }
}

void process(token* output, char* name) {
  if (is_decimal(name)) {
    output->type = LITERAL;
    output->literal_value = atoi(name);
    output->arg_no = -1;
  } else if (is_hex(name)) {
    output->type = LITERAL;
    char* end = name + strlen(name) - 2;
    output->literal_value = strtol(name + 2, &end, 16);
    output->arg_no = -1;
  } else if (strcmp(name, "lt") == 0) {
    output->type = LT;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strcmp(name, "le") == 0) {
    output->type = LE;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strcmp(name, "eq") == 0) {
    output->type = EQ;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strcmp(name, "ge") == 0) {
    output->type = GE;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strcmp(name, "gt") == 0) {
    output->type = GT;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strcmp(name, "drop") == 0) {
    output->type = DROP;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strcmp(name, "dup") == 0) {
    output->type = DUP;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strcmp(name, "swap") == 0) {
    output->type = SWAP;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strcmp(name, "rot") == 0) {
    output->type = ROT;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strcmp(name, "+") == 0) {
    output->type = PLUS;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strcmp(name, "-") == 0) {
    output->type = MINUS;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strcmp(name, "*") == 0) {
    output->type = MUL;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strcmp(name, "/") == 0) {
    output->type = DIV;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strcmp(name, "%") == 0) {
    output->type = MOD;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strcmp(name, "return") == 0) {
    output->type = RETURN;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strcmp(name, "and") == 0) {
    output->type = AND;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strcmp(name, "or") == 0) {
    output->type = OR;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strcmp(name, "not") == 0) {
    output->type = NOT;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strcmp(name, "if") == 0) {
    output->type = IF;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strcmp(name, "endif") == 0) {
    output->type = ENDIF;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strcmp(name, "else") == 0) {
    output->type = ELSE;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strcmp(name, "while") == 0) {
    output->type = WHILE;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strcmp(name, "endwhile") == 0) {
    output->type = ENDWHILE;
    output->literal_value = -1;
    output->arg_no = -1;
  } else if (strncmp(name, "set_arg", 7) == 0) {
    output->type = SET_ARG;
    output->literal_value = -1;
    output->arg_no = atoi(name + 7);
  } else if (strncmp(name, "get_arg", 7) == 0) {
    output->type = GET_ARG;
    output->literal_value = -1;
    output->arg_no = atoi(name + 7);
  } else if (strncmp(name, "defun", 5) == 0) {
    output->type = DEFUN;
    output->literal_value = -1;
    output->arg_no = atoi(name + 5);
  } else {
    output->type = IDENT;
    output->literal_value = -1;
    output->arg_no = -1;
  }
}

bool is_decimal(const char* str) {
  if (*str == '+' || *str == '-') {
    if (strlen(str) > 1) {
      str++;
    } else {
      return false;
    }
  }

  while (*str) {
    if (!isdigit((unsigned char)*str)) {
      return false;
    }
    str++;
  }

  return true;
}

bool is_hex(const char* str) {
  return *str == '0' && *(str + 1) == 'x';
}

bool is_whitespace(int* str) {
  return !(*str != ' ' && *str != '\t' && *str != '\n' && *str != '\v' &&
           *str != '\xA0' && *str != 13);
}

void print_token(FILE* f, token to_print) {
  static const char* type_strings[] = {
      "DEFUN", "IDENT",   "RETURN",   "PLUS",    "MINUS",    "MUL",
      "DIV",   "MOD",     "AND",      "OR",      "NOT",      "LT",
      "LE",    "EQ",      "GE",       "GT",      "IF",       "ELSE",
      "ENDIF", "WHILE",   "ENDWHILE", "DROP",    "DUP",      "SWAP",
      "ROT",   "GET_ARG", "SET_ARG",  "LITERAL", "BAD_TOKEN"};
  if (to_print.type == LITERAL) {
    fprintf(f, "%d\n", to_print.literal_value);
  } else if (to_print.type == GET_ARG || to_print.type == SET_ARG) {
    fprintf(f, "arg:%d\n", to_print.arg_no);
  } else {
    fprintf(f, "%s\n", type_strings[to_print.type]);
  }
}