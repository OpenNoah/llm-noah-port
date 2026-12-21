#ifndef VLCRYPT_H
#define VLCRYPT_H

/* The VLE file scrambler (vendor TU 0x4602F0..0x4608B0, no statics
 * besides the 256-byte permutation at .rodata 0x5CD0E0). VLStorage
 * runs it over the saved .vle data. Notes 16 §58.
 *
 * - The first 33 bytes are XORed with a one-byte key. vlEncrypt picks
 *   the key from rand() (never 0; 0 becomes 47) and returns it; the
 *   caller stores it and passes it back to vlDerypt.
 * - The 8-byte tail key is derived from the length and the XOR of the
 *   first 33 plaintext bytes (getTailKey). It runs before the head is
 *   scrambled when encrypting, and after it is restored when
 *   decrypting.
 * - Bytes 33.. are XORed with the tail key in 8-byte blocks, with
 *   reCreateKey stirring it every 15 blocks. */

typedef unsigned char uchar;

void  dealAhead33Byte(uchar* buf, uchar key, unsigned int len);
void  getTailKey(uchar* key, uchar* buf, unsigned int len);
void  reCreateKey(uchar* key);
void  dealTailData(uchar* buf, uchar* key, unsigned int len);
int   vlDerypt(uchar* buf, unsigned int len, uchar key);   /* vendor spelling */
uchar getAhead33ByteXor(unsigned int len);
uchar vlEncrypt(uchar* buf, unsigned int len);

#endif /* VLCRYPT_H */
