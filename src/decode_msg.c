#include "decode_msg.h"

#include "openssl/evp.h"
#include "stdlib.h"

int decode_msg(unsigned char key[32], unsigned char msg[48]) {
  unsigned int ciphertext_int[48] = {
      0x46, 0xac, 0x70, 0x98, 0xc5, 0x6c, 0xb6, 0x72, 0x32, 0x25, 0x59, 0x41,
      0xd9, 0x3c, 0x3e, 0xa7, 0xda, 0xca, 0x9e, 0x95, 0xbb, 0xdc, 0xe6, 0xcd,
      0x44, 0x16, 0x1c, 0x3d, 0xfe, 0x23, 0x0f, 0xec, 0x1f, 0x91, 0x43, 0x47,
      0x8b, 0x0f, 0xb9, 0xc8, 0x7b, 0xb9, 0x62, 0xcd, 0xc2, 0x8b, 0x06, 0x6d,
  };
  unsigned char iv[16] = {0x17, 0x93, 0x87, 0x69, 0x0c, 0x3f, 0xd7, 0xa3,
                          0x8d, 0xc5, 0xe5, 0xe1, 0xc7, 0x29, 0x27, 0x03};
  unsigned char ciphertext[48];
  int len;
  int ciphertext_len = 48;
  int decrypted_len;

  for (int i = 0; i < 48; i++) {
    ciphertext[i] = (unsigned char)ciphertext_int[i];
  }

  EVP_CIPHER_CTX* dec_ctx = EVP_CIPHER_CTX_new();
  if (!dec_ctx) {
    return EXIT_FAILURE;
  }

  if (EVP_DecryptInit(dec_ctx, EVP_aes_256_cbc(), key, iv) != 1) {
    EVP_CIPHER_CTX_free(dec_ctx);
    return EXIT_FAILURE;
  }

  if (EVP_DecryptUpdate(dec_ctx, msg, &len, ciphertext, ciphertext_len) != 1) {
    EVP_CIPHER_CTX_free(dec_ctx);
    return EXIT_FAILURE;
  }
  decrypted_len = len;

  if (EVP_DecryptFinal(dec_ctx, msg + len, &len) != 1) {
    EVP_CIPHER_CTX_free(dec_ctx);
    return EXIT_FAILURE;
  }
  decrypted_len += len;

  EVP_CIPHER_CTX_free(dec_ctx);
  msg[decrypted_len] = '\0';
  return EXIT_SUCCESS;
}
