#include "check_os.h"
#include "check_password.h"
#include "decode_msg.h"
#include "stdio.h"
#include "stdlib.h"
#include "utils.h"

int main(void) {
  // d98255835e0cece9b5a7553aafd169da631289cb6b6f3d6aafb102080ce6e76e
  if (check_os() != EXIT_SUCCESS) {
    print_err("А это не тот компьютер, доступ запрещён");
    return EXIT_FAILURE;
  }
  char input[65];
  printf("Please write password: ");
  int count = scanf("%64s", input);
  if (count != 1) {
    print_err("Пароль не добавлен");
    return EXIT_FAILURE;
  }
  unsigned char password[32];
  text_to_char_arr(input, password);
  if (check_password(password) != EXIT_SUCCESS) {
    print_err("Пароль не подходит");
    return EXIT_FAILURE;
  }
  printf("Пароль получен, идёт расшифровка сообщения\n");
  unsigned char msg[48];
  int res = decode_msg(password, msg);
  if (res != EXIT_SUCCESS) {
    print_err("Пароль ошибочен, расшифровка невозможна");
    return EXIT_FAILURE;
  }
  printf("Flag: %31s", msg);
  return EXIT_SUCCESS;
}
