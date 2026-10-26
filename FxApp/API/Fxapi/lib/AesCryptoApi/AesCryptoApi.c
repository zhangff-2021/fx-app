#include <stdio.h>  
#include <string.h>  
#include <stdlib.h>  
#include <openssl/aes.h>  
#include <openssl/pem.h>
#include <openssl/bio.h>
#include <openssl/evp.h>
#include "LogApi.h"
#include "AesCryptoApi.h"

char AESCryptoIV[17] = {"1122334455667788"};
char AESCryptoKey[17] = {"fxcdefgbijklmna"};

int base64_encode(char *in_str, int in_len, char *out_str)
{
	BIO *b64, *bio;
	BUF_MEM *bptr = NULL;
	size_t size = 0;

	if (in_str == NULL || out_str == NULL)
		return -1;

	b64 = BIO_new(BIO_f_base64());
	bio = BIO_new(BIO_s_mem());
	bio = BIO_push(b64, bio);

	BIO_write(bio, in_str, in_len);
	BIO_flush(bio);

	BIO_get_mem_ptr(bio, &bptr);
	memcpy(out_str, bptr->data, bptr->length -1);//-1去掉底层函数追加的换行符
	out_str[bptr->length -1] = '\0';
	size = bptr->length -1;

	BIO_free_all(bio);
	return size;
}

int base64_decode(char *in_str, int in_len, char *out_str)
{
	BIO *b64, *bio;
	int size = 0;

	if (in_str == NULL || out_str == NULL)
		return -1;

	b64 = BIO_new(BIO_f_base64());
	BIO_set_flags(b64, BIO_FLAGS_BASE64_NO_NL);

	bio = BIO_new_mem_buf(in_str, in_len);
	bio = BIO_push(b64, bio);

	size = BIO_read(bio, out_str, in_len);
	out_str[size] = '\0';

	BIO_free_all(bio);
	return size;
}

/*
 *param:
 *  input :
 *    plain_buf:        plain buffer which need to encrypt
 *    enc_buf_len:    max length of enc string
 *    plain_buf_len:  real length of plain buffer
 *  output:

 *    enc_buf:          the buf store the encrypted and base64 string
 *return value:
 *  -1:     error
 *  other: length of encrypted base64 string
 */
int func_AEScryptoEnc(const char *key, char *plain_buf, int plain_buf_len, 
        char *enc_buf, int enc_buf_len)
{
	AES_KEY aes;  
	int len = 0, i = 0;
	unsigned char tmp_enc_buf[512] = {0};
	unsigned char iv[AES_BLOCK_SIZE] = {0};        // init vector  

	memset(enc_buf, 0, enc_buf_len);
	if(enc_buf_len <plain_buf_len/3*4)
	{
		//enc buffer not enough
		return FUNC_RET_FAILED;
	}
	// Set encryption key  
	for (i=0; i<AES_BLOCK_SIZE; ++i) {  
		iv[i] = 0;  
	} 

	if (AES_set_encrypt_key((unsigned char*)key, 128, &aes) < 0) {  
		//FxLog("Unable to set encryption key in AES\n");  
		FxLog(LOG_LEVEL_ERROR, "AES", "Unable to set encryption key in AES\n");
		return FUNC_RET_FAILED;
	}  
	if ((plain_buf_len + 1) % AES_BLOCK_SIZE == 0) {  
		len = plain_buf_len + 1;  
	} else {  
		len = ((plain_buf_len + 1) / AES_BLOCK_SIZE + 1) * AES_BLOCK_SIZE;  
	}

	//AES_cbc_encrypt(plain_buf, tmp_enc_buf, len, &aes, iv, AES_ENCRYPT);  
    AES_ecb_encrypt((unsigned char *)plain_buf, tmp_enc_buf, &aes, AES_ENCRYPT);
	//print_enc_buf(tmp_enc_buf, len);  

	len = base64_encode((char *)tmp_enc_buf, len, (char *)enc_buf);

    #if 0
    if (enc_buf[len - 1] == '\n')
    {
        enc_buf[len - 1] = '\0';
        len = len - 1;
    }
    #endif

	return len;

}

/*
 *param:
 *  input :
 *    enc_buf:          the buf store the 
 *    enc_buf_len:    current length of enc base64 string
 *    plain_buf_len:  max length of plain buffer
 *  output:
 *    plain_buf:        plain buffer
 *return value:
 *  0 success
 *  -1 error
 */
int func_AEScryptoDec(const char *key, char *enc_buf, int enc_buf_len, 
        char *plain_buf, int plain_buf_len)
{
	AES_KEY aes;  
	int i = 0, len = 0;
	unsigned char tmp_enc_buf[512] = {0};
	unsigned char iv[AES_BLOCK_SIZE] = {0};        // init vector  

	memset(plain_buf, 0, plain_buf_len );
	if(plain_buf_len<enc_buf_len/4*3)
	{
		//plain buffer not enough
		return FUNC_RET_FAILED;
	}

	// Set encryption key  
	for (i=0; i<AES_BLOCK_SIZE; ++i) {  
		iv[i] = 0;  
	} 

	if (AES_set_decrypt_key((unsigned char*)key, 128, &aes) < 0) {  
		//FxLog("Unable to set decryption key in AES\n");  
		return FUNC_RET_FAILED;
	}  

	len = base64_decode((char *)enc_buf, strlen((char *)enc_buf), (char *)tmp_enc_buf);
	//print_enc_buf(tmp_enc_buf, len);  
	//AES_cbc_encrypt(tmp_enc_buf, plain_buf, len, &aes, iv,  AES_DECRYPT);  
    AES_ecb_encrypt((unsigned char*)tmp_enc_buf, (unsigned char*)plain_buf, &aes, AES_DECRYPT);

	return FUNC_RET_SUCCESS;
}

void aes_cbc_pcsk5_encrypt(char* pcInput, int nLen, char* pcOut)
{
    if(nLen <= 0)
    {
        return ;
    }
    
    int n = 0, nNumber = 0;
    AES_KEY aes;
    char iv[128];
    char key[128];
    char encrypt_string[1024] = { 0 };
    int iv_len = strlen(AESCryptoIV);
    int key_len = strlen(AESCryptoKey);

    memcpy(iv, AESCryptoIV, iv_len);
    memcpy(key, AESCryptoKey, key_len);
    iv[iv_len] = '\0';
    key[key_len] = '\0';
    
    int nBei = nLen / AES_BLOCK_SIZE + 1;
    int nTotal = nBei * AES_BLOCK_SIZE;
    char *enc_s = (char*)malloc(nTotal+1);
    
    //FxLog("nBei=%d, nTotal=%d, nLen=%d, pcInput=%s\n",nBei, nTotal, nLen, pcInput);

    //KCS5Padding：填充的原则是,如果长度少于16个字节，需要补满16个字节，补(16-len)个(16-len)例如：
    //"31325980"这个节符串是8个字节，16-8=8,补满后如：31325980+8个十进制的8
    //如果字符串长度正好是16字节，则需要再补16个字节的十进制的16。
    if (nLen % 16 > 0)
    {
        nNumber = nTotal - nLen;
        //FxLog("padding number=%d\n", nNumber);
    }
    else
    {
        nNumber = 16;
    }

    memset(enc_s, nNumber, nTotal);
    enc_s[nTotal] = '\0';
    memcpy(enc_s, pcInput, nLen);
    //FxLog("enc_s=%s\n", enc_s);

    //设置加密密钥，16字节
    if (AES_set_encrypt_key((unsigned char*)key, 128, &aes) < 0)
    {
        //FxLog("Unable to set encryption key in AES\n");
        free(enc_s);
        enc_s = NULL;
        return ;
    }

    AES_cbc_encrypt((unsigned char *)enc_s, (unsigned char*)encrypt_string, nTotal, &aes, (unsigned char*)iv, AES_ENCRYPT);
    n = strlen(encrypt_string);
    base64_encode(encrypt_string, nTotal, pcOut);
    n = strlen(pcOut);
    //FxLog("base64值:%s\n", pcOut);

    free(enc_s);
}

void aes_cbc_pcsk5_decrypt(char* pcInput, int nLen, char* pcOut)
{
    int i = 0;
    AES_KEY aes;
    char iv[128];
    char key[128];
    char decrypt_string[1024] = { 0 };
    int iv_len = strlen(AESCryptoIV);
    int key_len = strlen(AESCryptoKey);

    memcpy(iv, AESCryptoIV, strlen(AESCryptoIV));
    memcpy(key, AESCryptoKey, strlen(AESCryptoKey));
    iv[iv_len] = '\0';
    key[key_len] = '\0';
    
    int nBei = nLen / AES_BLOCK_SIZE + 1;
    int nTotal = nBei * AES_BLOCK_SIZE;
    //设置解密密钥，16字节
    if (AES_set_decrypt_key((unsigned char*)key, 128, &aes) < 0)
    {
        fprintf(stderr, "Unable to set decryption key in AES\n");
        exit(-1);
    }

    base64_decode(pcInput, strlen(pcInput), decrypt_string);
    AES_cbc_encrypt((unsigned char*)decrypt_string, (unsigned char*)pcOut, nTotal, &aes, (unsigned char*)iv, AES_DECRYPT);
    for(i=0; i<strlen(pcOut); i++)
    {
        if(!(pcOut[i]>=48 && pcOut[i]<=57))
           pcOut[i]=0;
    }

    //FxLog("decrypt number=%s\n", pcOut);

}

