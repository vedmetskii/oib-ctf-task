#include "check_password.h"
#include "decode_msg.h"
#include "stdio.h"
#include "stdlib.h"
#include "utils.h"

int main(void) {
  // d98255835e0cece9b5a7553aafd169da631289cb6b6f3d6aafb102080ce6e76e
  unsigned char password[32] = {0xd9, 0x82, 0x55, 0x83, 0x5e, 0x0c, 0xec, 0xe9,
                                0xb5, 0xa7, 0x55, 0x3a, 0xaf, 0xd1, 0x69, 0xda,
                                0x63, 0x12, 0x89, 0xcb, 0x6b, 0x6f, 0x3d, 0x6a,
                                0xaf, 0xb1, 0x02, 0x08, 0x0c, 0xe6, 0xe7, 0x6e};
  // printf("Please write password: ");
  // int count = scanf("%31s", password);
  // if (count != 1) {
  //   print_err("Password not added");
  //   return EXIT_FAILURE;
  // }
  if (check_password(password) != EXIT_SUCCESS) {
    print_err("Password not is correct");
    return EXIT_FAILURE;
  }
  printf("PASSWORD ACCEPTED\n");
  unsigned char msg[48];
  int res = decode_msg(password, msg);
  if (res != EXIT_SUCCESS) {
    print_err("Error in decoding");
    return EXIT_FAILURE;
  }
  printf("Flag: %31s", msg);
  return EXIT_SUCCESS;
}
