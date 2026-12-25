#include <ctype.h>
#include <errno.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1024

#define DEBUG 0

// TODO: ADD POWERS (^) & ADD HEXADECIMAL COVERTORS(i like hex :P )

typedef enum {
  OP_EMPTY = 0,
  OP_ADD = '+',
  OP_SUB = '-',
  OP_MUL = '*',
  OP_DIV = '/',
  OP_POW = '^',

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

  long element;
  token_type_t type;

} token_t;

typedef struct {
  size_t tok;
  size_t opr;
  size_t oprt;

} counter_t;

token_t const NULL_TOKEN = {0};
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

int op_prec(op_t operator) {

  switch (operator) {

  case '+':
  case '-':
    return 1;
  case '*':
  case '/':
    return 2;

  case '^':
    return 3;

  default:
    return 0;
  }
}

void assign_tok(token_t *tok, token_type_t type, char *str, int pos,
                counter_t *count, char **strend, int sign) {

  if (type == TOK_OPERAND) {

    tok[count->tok].element = sign * strtol(str + pos, strend, 10);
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
  ++count->tok;
}

// ISSUE: single double unaryies also are kinda broken such as --8

void tokenizer(char *str, token_t *tok, counter_t *count) {

  size_t STRlen[2] = {0};
  size_t skipCOUNT = 0;

  int expected_sign = 1;

  char empty;
  char *strend = &empty;
  for (int i = 0; str[i] != '\0'; ++i) {

    if (isspace((unsigned char)str[i]))
      continue; // TODO: avoid this using strtol properities and/or add a new
                // function called detect incorrect
    else if (str[i] == '=')
      break;

    if (isparenthesis((unsigned char)str[i])) {
      assign_tok(tok, TOK_PAREN, str, i, count, &strend, expected_sign);
    } else if (isoperator((unsigned char)str[i])) {

      if (i == 0 || tok[count->tok - 1].type == TOK_OPERATOR ||
          (tok[count->tok - 1].type == TOK_PAREN &&
           tok[count->tok - 1].element != ')'))
        switch (str[i]) {
        case OP_SUB:
          expected_sign = -1;
          break;
        case OP_ADD:
          break;
        default:
          printf("Invalid unary value\n");
          BRAKE = true;
          break;
        }
      else
        assign_tok(tok, TOK_OPERATOR, str, i, count, &strend, expected_sign);

    } else if (isdigit((unsigned char)str[i])) {

      assign_tok(tok, TOK_OPERAND, str, i, count, &strend, expected_sign);

      expected_sign = 1;

      STRlen[1] = strlen(str + i);
      STRlen[0] = strlen(strend);
      skipCOUNT = STRlen[1] - STRlen[0] - 1;
      i += skipCOUNT;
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

  if (DEBUG) {
    for (int i = 0; i < j + 1; ++i) {
      printf(tok[i].type == TOK_OPERAND ? "%i " : "%c ", (int)tok[i].element);
    }
    puts("");
  }
  return j + 1;
}

double RPN_solver(token_t *tok, counter_t count) {

  long stack[MAX / 2] = {0};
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

// TODO: merge shunting yard into tokenizer

long Do_MATH(char *str) {

  counter_t count = {0};
  token_t tok[MAX / 2] = {0};

  tokenizer(str, tok, &count);

  count.tok = shunting_yard(tok, &count);

  if (count.tok == 0) {
    printf("DO_MATH ERROR : No operators detected\n");
    return 0; //  TODO: change return to return a ptr to aboves text as  error
  }

  return RPN_solver(tok, count);
}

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
