#include "shunting_yard.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// TODO: ADD POWERS (^) & ADD HEXADECIMAL COVERTORS(i like hex :P )

int main(int argc, char *argv[]) {

  system("clear");

  char str[MAX] = {0};

  if (argc > 1 && strcmp(argv[1], "-CLI") == 0) {

    printf("\t\tCLI calculator\n\n");

    while (NULL != fgets(str, sizeof str, stdin)) {
      double answer = Do_MATH(str);
      printf("The answer is : %.0lf\n\n", answer);
    }
  } else
    puts("No arguments taken, try -CLI");

  return 0;
}
