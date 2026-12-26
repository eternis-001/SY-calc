#include <stddef.h>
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

  double NUM;
  char OP;
  token_type_t type;

} token_t;

typedef enum {
  no_error = 0,
  ERROR_DivByZero,
  ERROR_BadParen,
  ERROR_notokens

} mathReturn_t;

int isparenthesis(unsigned char ch);

int isoperator(unsigned char ch);

int op_prec(op_t op);

void assign_char(token_t *tok, token_type_t type, char *str, size_t pos,
                 size_t *count);

void assign_num(int sign, token_t *tok, size_t *count, char *str, char **strend,
                int pos);

void tokenizer(char *str, token_t *tok, size_t *count, mathReturn_t *error);

int shunting_yard(token_t *tok, size_t *count, mathReturn_t *error);

double RPN_solver(token_t *tok, size_t count, mathReturn_t *error);

mathReturn_t Do_MATH(char *str, double *answer);
