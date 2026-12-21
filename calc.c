#include <ctype.h>
#include <errno.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1024

// TODO: ADD POWERS (^) & ADD HEXADECIMAL COVERTORS(i like hex :P )

typedef enum {

  OP_ADD = '+',
  OP_SUB = '-',
  OP_MUL = '*',
  OP_DIV = '/',
  OP_EMPTY = 0
} op_t;

typedef enum {
  TOK_NONE = 0,
  TOK_OPERATOR,
  TOK_OPERAND,
  TOK_PAREN

} token_type_t;

typedef union {

  double NUM;
  char OPP;

} element_t;

typedef struct {

  size_t position;
  long element;
  token_type_t type;

} token_t;

typedef struct {
  size_t tok;
  size_t opr;
  size_t oprt;

} counter_t;

token_t NULL_TOKEN = {0};
bool BRAKE = true;

int isparenthesis(unsigned char ch) {

  if (ch == '(' || ch == ')')
    return 1;
  else
    return 0;
}

int isoperator(unsigned char ch) {

  if (ch == OP_ADD || ch == OP_SUB || ch == OP_MUL || ch == OP_DIV)
    return 1;
  else

    return 0;
}
void assign_tok(token_t *tok, token_type_t type, char *str, int pos,
                counter_t *count, char **strend) {

  if (type == TOK_OPERAND) {

    tok[count->tok].element = strtol(str + pos, strend, 10);
    tok[count->tok].type = TOK_OPERAND;
    ++count->opr;

  } else if (type == TOK_OPERATOR) {

    tok[count->tok].element = str[pos];
    tok[count->tok].type = TOK_OPERATOR;
    ++count->oprt;
  } else if (type == TOK_PAREN) {

    tok[count->tok].element = str[pos];
    tok[count->tok].type = TOK_PAREN;
  }

  tok[count->tok].position = 1 + count->tok;
  ++count->tok;
}

void tok_leftshift(token_t *tok, counter_t *count, int starting_point) {

  for (size_t j = starting_point; j < count->tok; ++j) {
    tok[j - 1] = tok[j];
    tok[j] = NULL_TOKEN;
    tok[j - 1].position--;
  }

  --count->tok;
  --count->oprt;
}

void tokenizer(char *str, token_t *tok, counter_t *count) {

  size_t STRlen[2] = {0};
  size_t skipCOUNT = 0;

  char empty;
  char *strend = &empty;
  for (int i = 0; str[i] != '\0'; ++i) {

    if (isspace((unsigned char)str[i]))
      continue; // TODO: avoid this using strtol properities and/or add a new
                // function called detect incorrect
    else if (str[i] == '=')
      break;

    if (isparenthesis((unsigned char)str[i])) {
      assign_tok(tok, TOK_PAREN, str, i, count, &strend);
    }

    else if (isoperator((unsigned char)str[i])) {

      assign_tok(tok, TOK_OPERATOR, str, i, count, &strend);

    } else if (isdigit((unsigned char)str[i])) {

      assign_tok(tok, TOK_OPERAND, str, i, count, &strend);

      STRlen[1] = strlen(str + i);
      STRlen[0] = strlen(strend);
      skipCOUNT = STRlen[1] - STRlen[0] - 1;
      i += skipCOUNT;
    }
  }
}

int op_prec(op_t operator) {

  switch (operator) {

  case '+':
  case '-':
    return 1;
  case '*':
  case '/':
    return 2;

  default:
    return 0;
  }
}

void sign_fixer(token_t *tok, counter_t *count) {

  if (tok->type == TOK_OPERATOR) {

    tok[1].element *= -1;
    tok_leftshift(tok, count, 1);
  }

  for (size_t i = 2; i <= count->tok; ++i) {

    if (tok[i].type == TOK_OPERATOR && tok[i - 1].type == TOK_OPERATOR) {

      if (tok[i].element == OP_SUB) {
        tok[i + 1].element *= -1;
        tok_leftshift(tok, count, i + 1);
      } else if (tok[i].element == OP_ADD) {
        tok_leftshift(tok, count, i + 1);
      }
    }
  }
}

int shunting_yard(token_t *tok, counter_t *count) {

  int j = -1;
  int top = -1;
  char op_stack[MAX / 2] = {0};
  static token_t output_queue[MAX / 2] = {0};

  for (size_t i = 0; i < count->tok; ++i) {

    if (tok[i].type == TOK_OPERAND) {
      output_queue[++j] = tok[i];
    }

    if (tok[i].type == TOK_OPERATOR) {
      while (top != -1 && op_prec(tok[i].element) <= op_prec(op_stack[top])) {
        output_queue[++j].element = op_stack[top--];
        output_queue[j].type = TOK_OPERATOR;
      }
      op_stack[++top] = tok[i].element;
    }

    if (tok[i].type == TOK_PAREN && tok[i].element == '(')
      op_stack[++top] = tok[i].element;

    if (tok[i].type == TOK_PAREN && tok[i].element == ')') {

      while (op_stack[top] != '(') {
        output_queue[++j].element = op_stack[top--];
        output_queue[j].type = TOK_OPERATOR;
      }

      top--;
    }
  }
  while (top != -1) {
    output_queue[++j].element = op_stack[top--];
    output_queue[j].type = TOK_OPERATOR;
  }

  for (int i = 0; i < j + 1; ++i) {
    tok[i] = output_queue[i];
  }

  return j + 1;
}

// TODO: add ~ as negetive unary detectors, must also merge sign fixer into
// tokenizer, after which i can merge shunting yard into tokenizer which would
// hasten everything

long Do_MATH(char *str) {

  long answer = 0;

  counter_t count = {0};
  token_t tok[MAX / 2] = {0};

  tokenizer(str, tok, &count);

  sign_fixer(tok, &count);

  count.tok = shunting_yard(tok, &count);

  if (count.tok == 0) {
    printf("DO_MATH ERROR : No operators detected\n");
    return 0; //  TODO: change return to return a ptr to aboves text as  error
  }

  long stack[1] = {0};
  size_t top = 0;

  long L_variable = 0, R_variable = 0;

  for (size_t i = 0; i < count.tok; ++i) {

    if (tok[i].type == TOK_OPERAND)
      stack[top++] = tok[i].element;

    if (tok[i].type == TOK_OPERATOR) {

      R_variable = stack[--top];
      L_variable = stack[--top];

      if (tok[i].element == OP_DIV && R_variable == 0) {
        errno = 1;
        perror("Tried to divide by ZERO ");
        BRAKE = true;
        break;
      }

      switch (tok[i].element) {

      case OP_ADD:
        stack[top++] = L_variable + R_variable;
        break;

      case OP_SUB:
        stack[top++] = L_variable - R_variable;
        break;

      case OP_MUL:
        stack[top++] = L_variable * R_variable;
        break;

      case OP_DIV: {
      }
        stack[top++] = L_variable / R_variable;
        break;

      default:
        printf("CASE ERROR AT i = %zu : Invalid operator\n", i);
      }
    }
  }

  return stack[0];
}

// TODO: Should reset global variables;
// TODO: lower latency by making more global variables if they meet the criteria

int main(int argc, char *argv[]) {

  system("clear");

  BRAKE = false;

  char str[MAX] = {0};

  if (argc > 1 && strcmp(argv[1], "-CLI") == 0) {

    printf("\t\tCLI calculator\n\n");

    while (NULL != fgets(str, sizeof str, stdin)) {
      double answer = Do_MATH(str);

      if (BRAKE == true) {
        return errno;
      }

      printf("The answer is : %.0lf\n\n", answer);
    }
  } else
    puts("No arguments taken, try -CLI");

  return 0;
}
