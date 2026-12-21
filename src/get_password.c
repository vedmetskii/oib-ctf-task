#include "get_password.h"

#include "stdio.h"
#include "stdlib.h"
#include "string.h"

int get_password(char out_buff[65]) {
  char input[17];
  printf("Please write password: ");
  int count = scanf("%16s", input);
  if (count != 1) {
    return EXIT_FAILURE;
  }
  strcpy(out_buff, input);
  strcat(out_buff, "b5a7553aafd169da631289cb6b6f3d6aafb102080ce6e76e");
  return EXIT_SUCCESS;
}
