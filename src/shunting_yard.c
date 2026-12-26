#include "shunting_yard.h"
#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define DEBUG 0

// TODO: ADD POWERS (^) & ADD HEXADECIMAL COVERTORS(i like hex :P )
// ISSUE: single double unaryies also are kinda broken such as --8
// TODO: change code to allow for usage of float numbers in the calc.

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

int op_prec(op_t op) {

  switch (op) {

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

void assign_char(token_t *tok, token_type_t type, char *str, size_t pos,
                 size_t *count) {

  tok[*count].OP = str[pos];
  tok[*count].type = type;
  ++*count;
}

void assign_num(int sign, token_t *tok, size_t *count, char *str, char **strend,
                int pos) {

  tok[*count].NUM = sign * strtod(str + pos, strend);
  tok[*count].type = TOK_OPERAND;

  ++*count;
}
void tokenizer(char *str, token_t *tok, size_t *count, mathReturn_t *error) {

  size_t STRlen[2] = {0};
  size_t skipCOUNT = 0;
  int expected_sign = 1;
  char *strend;

  for (int i = 0; str[i] != '\0'; ++i) {

    if (isspace((unsigned char)str[i]))
      continue;
    else if (str[i] == '=')
      break;

    if (isparenthesis((unsigned char)str[i])) {

      if (i == 0 && str[i] == ')') {
        *error = ERROR_BadParen;
        printf("error ')' at the begining of the string \n");
        break;

      } else
        assign_char(tok, TOK_PAREN, str, i, count);

    } else if (isoperator((unsigned char)str[i])) {
      if (i == 0 || tok[*count - 1].type == TOK_OPERATOR ||
          (tok[*count - 1].type == TOK_PAREN && tok[*count - 1].OP != ')'))
        switch (str[i]) {
        case OP_SUB:
          expected_sign = -1;
          break;
        case OP_ADD:
          break;
        default:
          printf("Invalid unary value\n");
          break;
        }
      else
        assign_char(tok, TOK_OPERATOR, str, i, count);

    } else if (isdigit((unsigned char)str[i])) {

      assign_num(expected_sign, tok, count, str, &strend, i);

      expected_sign = 1;

      STRlen[1] = strlen(str + i);
      STRlen[0] = strlen(strend);
      skipCOUNT = STRlen[1] - STRlen[0] - 1;
      i += skipCOUNT;
    }
  }
}

int shunting_yard(token_t *tok, size_t *count, mathReturn_t *error) {

  int seenL = 0, seenR = 0;
  int j = -1;
  int top = -1;
  char op_stack[MAX / 2] = {0};

  static token_t output_queue[MAX / 2] = {0};

  for (size_t i = 0; i < *count; ++i) {

    if (tok[i].type == TOK_OPERAND) {
      output_queue[++j] = tok[i];
    }

    if (tok[i].type == TOK_OPERATOR) {

      while (top != -1 && op_prec(tok[i].OP) <= op_prec(op_stack[top])) {
        output_queue[++j].OP = op_stack[top--];
        output_queue[j].type = TOK_OPERATOR;
      }

      op_stack[++top] = tok[i].OP;
    }

    if (tok[i].type == TOK_PAREN && tok[i].OP == '(') {
      op_stack[++top] = tok[i].OP;
      seenL++;
    }

    if (tok[i].type == TOK_PAREN && tok[i].OP == ')') {

      while (op_stack[top] != '(') {
        output_queue[++j].OP = op_stack[top--];
        output_queue[j].type = TOK_OPERATOR;
      }
      seenR++;
      top--;
    }
  }
  while (top != -1) {
    output_queue[++j].OP = op_stack[top--];
    output_queue[j].type = TOK_OPERATOR;
  }

  for (int i = 0; i < j + 1; ++i) {
    tok[i] = output_queue[i];
  }

  if (seenL != seenR) {
    printf("You missed a parenthesis somewhere...\n");
    *error = ERROR_BadParen;
  }

  if (DEBUG) {
    for (int i = 0; i < j + 1; ++i) {
      if (tok[i].type == TOK_OPERAND)
        printf("%i ", (int)tok[i].NUM);
      else
        printf("%c ", (int)tok[i].OP);
    }
    puts("");
  }
  return j + 1;
}

double RPN_solver(token_t *tok, size_t count, mathReturn_t *error) {

  long stack[MAX / 2] = {0};
  size_t top = 0;

  long L_variable = 0, R_variable = 0;

  for (size_t i = 0; i < count; ++i) {

    if (tok[i].type == TOK_OPERAND)
      stack[top++] = tok[i].NUM;

    if (tok[i].type == TOK_OPERATOR) {

      R_variable = stack[--top];
      L_variable = stack[--top];

      if (tok[i].OP == OP_DIV && R_variable == 0) {
        perror("Tried to divide by ZERO ");
        *error = ERROR_DivByZero;
        break;
      }

      switch (tok[i].OP) {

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
        printf("RPN_solver ERROR AT i = %zu : Invalid operator\n", i);
      }
    }
  }

  return stack[0];
}

mathReturn_t Do_MATH(char *str, double *answer) {

  size_t token_count = 0;
  token_t tok[MAX / 2] = {0};
  mathReturn_t current_error = no_error;

  tokenizer(str, tok, &token_count, &current_error);

  token_count = shunting_yard(tok, &token_count, &current_error);

  if (token_count == 0) {
    printf("DO_MATH ERROR : No tokens detected\n");
    return ERROR_notokens;
  }

  *answer = RPN_solver(tok, token_count, &current_error);

  return current_error;
}
