#include "decode_msg.h"

#include "openssl/err.h"
#include "openssl/evp.h"
#include "stdlib.h"
#include "utils.h"

int decode_msg(unsigned char key[32], unsigned char msg[48]) {
  // ac4698706cc572b6253241593cd9a73ecada959edcbbcde616443d1c23feec0f911f47430f8bc8b9b97bcd628bc26d06
  unsigned int ciphertext_int[48] = {
      0xac, 0x46, 0x98, 0x70, 0x6c, 0xc5, 0x72, 0xb6, 0x25, 0x32, 0x41, 0x59,
      0x3c, 0xd9, 0xa7, 0x3e, 0xca, 0xda, 0x95, 0x9e, 0xdc, 0xbb, 0xcd, 0xe6,
      0x16, 0x44, 0x3d, 0x1c, 0x23, 0xfe, 0xec, 0x0f, 0x91, 0x1f, 0x47, 0x43,
      0x0f, 0x8b, 0xc8, 0xb9, 0xb9, 0x7b, 0xcd, 0x62, 0x8b, 0xc2, 0x6d, 0x06};
  // 179387690c3fd7a38dc5e5e1c7292703
  unsigned char iv[16] = {0x17, 0x93, 0x87, 0x69, 0x0c, 0x3f, 0xd7, 0xa3,
                          0x8d, 0xc5, 0xe5, 0xe1, 0xc7, 0x29, 0x27, 0x03};
  unsigned char ciphertext[32];
  int len;
  int ciphertext_len = 48;
  int decrypted_len;

  for (int i = 0; i < 32; i++) {
    ciphertext[i] = (unsigned char)ciphertext_int[i];
  }

  EVP_CIPHER_CTX* dec_ctx = EVP_CIPHER_CTX_new();
  if (!dec_ctx) {
    ERR_print_errors_fp(stderr);
    return EXIT_FAILURE;
  }

  if (EVP_DecryptInit(dec_ctx, EVP_aes_256_cbc(), key, iv) != 1) {
    print_err("test 1");
    EVP_CIPHER_CTX_free(dec_ctx);
    ERR_print_errors_fp(stderr);
    return EXIT_FAILURE;
  }

  if (EVP_DecryptUpdate(dec_ctx, msg, &len, ciphertext, ciphertext_len) != 1) {
    print_err("test 2");
    EVP_CIPHER_CTX_free(dec_ctx);
    ERR_print_errors_fp(stderr);
    return EXIT_FAILURE;
  }
  decrypted_len = len;

  if (EVP_DecryptFinal(dec_ctx, msg + len, &len) != 1) {
    print_err("test 3");
    EVP_CIPHER_CTX_free(dec_ctx);
    ERR_print_errors_fp(stderr);
    return EXIT_FAILURE;
  }

  decrypted_len += len;
  EVP_CIPHER_CTX_free(dec_ctx);
  msg[decrypted_len] = '\0';
  return EXIT_SUCCESS;
}
