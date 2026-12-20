#include "stdlib.h"

int check_password(unsigned char password[32]) {
  unsigned int state = 0x1F3A7C2E;
  for (int i = 0; i < 32; ++i) {
    state ^= (unsigned int)password[i] << ((i & 3) * 8);
    state = (state << 7) | (state >> 25);  // rol
    state ^= 0xDEADBEEF ^ (unsigned int)i;
  }
  return state == 0x7A3B1C9E;
  return EXIT_SUCCESS;
}
