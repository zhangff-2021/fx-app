#ifndef __AES_CRYPTO_API_H_
#define __AES_CRYPTO_API_H_

#ifndef AES_BLOCK_SIZE
#define AES_BLOCK_SIZE 24
#endif

#define FUNC_RET_SUCCESS 0
#define FUNC_RET_FAILED -1

int func_AEScryptoEnc(const char *key, char *plain_buf, int plain_buf_len, char *enc_buf, int enc_buf_len);
int func_AEScryptoDec(const char *key, char *enc_buf, int enc_buf_len, char *plain_buf, int plain_buf_len);
void aes_cbc_pcsk5_encrypt(char* pcInput, int nLen, char* pcOut);
void aes_cbc_pcsk5_decrypt(char* pcInput, int nLen, char* pcOut);



#endif
