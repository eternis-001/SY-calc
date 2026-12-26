#include "shunting_yard.h"
#include <stdio.h>
#include <stdlib.h>

int main() {

  system("clear");

  char str[MAX * 2] = {0};
  double answer;

  printf("\t\tCLI calculator\n\n");

  while (NULL != fgets(str, sizeof str, stdin)) {
    mathReturn_t ret = Do_MATH(str, &answer);
    if (ret == no_error)
      printf("The answer is : %.1lf\n\n", answer);
  }

  return 0;
}
