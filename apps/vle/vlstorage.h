#ifndef VLSTORAGE_H
#define VLSTORAGE_H

/* VLStorage: the .vle container (vendor TU 0x4637F0..0x4661AC, which
 * also holds isExistsSDCard, GetDiskFreeSize, CheckDiskFree,
 * saveDataToFile and readDataFromFile). A file is a 64-byte header
 * followed by three blobs: info, data, res. The data blob is scrambled
 * with vlEncrypt (vlcrypt.h). Every operation stores its result in
 * m_error and returns it:
 *   0 ok              5 fseek failed       10 decrypt failed
 *   1 null path       6 disk nearly full   11 unsupported version
 *   2 version >= 5    8 short/bad header   14 nothing to output
 *   3 open for read   9 encrypt failed     15 in progress
 *   4 open for write
 * Notes 16 §59. */

#include <stdint.h>
typedef unsigned char uchar;

struct tagVLData {
    uchar* data;    /* +0 */
    int32_t   size;    /* +4 */
    bool   owned;   /* +8: data came from newVLData (delete[] it) */
};

class VLStorage
{
public:
    VLStorage();
    ~VLStorage();

    int  open(const char* path);
    int  save(const char* path);

    /* Borrow a caller's buffer (not freed by VLStorage). The three
     * wrappers are uncalled in the vendor; the names are ours. */
    int  setGeneralData(tagVLData* d, uchar* buf, int32_t size);
    int  setInfoData(uchar* buf, int32_t size);
    int  setDataData(uchar* buf, int32_t size);
    int  setResData(uchar* buf, int32_t size);

    /* Write one blob to its own file. outputInfo is uncalled. */
    int  outputVLData(tagVLData* d, const char* path);
    int  outputInfo(const char* path);
    int  outputData(const char* path);
    int  outputRes(const char* path);

    /* Load one blob from a whole file. setInfoURL is uncalled. */
    int  setGeneralURL(tagVLData* d, const char* path);
    int  setInfoURL(const char* path);
    int  setDataURL(const char* path);
    int  setResURL(const char* path);

private:
    friend class VLEMainWindow;   /* openFromFile reads m_version */
    friend int main(int, char **);   /* tools/vle_probe */
    void delVLData(tagVLData* d);
    void newVLData(tagVLData* d, int32_t size);

    /* The header, read and written as 64 raw bytes. */
    char      m_magic[6];      /* +0  "NOAHVL" */
    uchar     m_version;       /* +6  5 from the ctor; open needs <= 4 */
    uchar     m_b7;            /* +7  1; open needs <= 1 */
    uchar     m_b8;            /* +8  0 */
    uchar     m_encrypted;     /* +9  1 when the data blob is scrambled */
    uchar     m_encVersion;    /* +10 1; open needs <= 1 */
    uchar     m_b11;           /* +11 0 */
    char      m_author[20];    /* +12 "Carl Van" after save */
    int32_t      m_offset[4];     /* +32 info, data, res, unused (-1) */
    int32_t      m_end;           /* +48 end of res */
    uchar     m_key;           /* +52 the vlEncrypt key, 0xff if none */
    uchar     m_reserved[11];  /* +53 0xff */

    int       m_error;         /* +64 */
    tagVLData m_res;           /* +68 */
    tagVLData m_data;          /* +80 */
    tagVLData m_info;          /* +92 */
};

/* .data 0x6442E0 (68 B): the message for each error code above, shown
 * by VLEMainWindow (openFromFile, procSave). Entries 9 and 10 share one
 * string; entry 16 is a null terminator. */
extern const char* VL_ERROR_MSG[17];

int  isExistsSDCard();
long long GetDiskFreeSize(const char* path);
bool CheckDiskFree(const char* path);

#endif /* VLSTORAGE_H */
