#include <stdlib.h>
#define MAX 1024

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

int isparenthesis(unsigned char ch);

int isoperator(unsigned char ch);

int op_prec(op_t op);

void assign_tok(token_t *tok, token_type_t type, char *str, int pos,
                counter_t *count, char **strend, int sign);

void tokenizer(char *str, token_t *tok, counter_t *count);

int shunting_yard(token_t *tok, counter_t *count);

double RPN_solver(token_t *tok, counter_t count);

double Do_MATH(char *str);
