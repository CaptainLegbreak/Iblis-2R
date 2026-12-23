// SHA-1 of a buffer in one call: picks the hardware (SHA extensions) or software block function, hashes the data,
// pads it with 0x80, zeros and the big-endian bit count, and writes the five state words big-endian to pDigest.

#include <stdlib.h>

bool sub_00000001412C4660();   // 0x00000001412C4660

struct Sha1_1414D0A30
{
    union
    {
        unsigned long long nHeader;   // 0x00
        struct
        {
            int nImpl;   // 0x00
            int nUnused;   // 0x04
        };
    };
    unsigned long long nBitCount;   // 0x08
    unsigned int aState[5];   // 0x10
    unsigned char aBuffer[0x40];   // 0x24
};

typedef void (*Sha1Update_1414D0A30)(Sha1_1414D0A30* pContext, const void* pData, unsigned long long nSize);
extern Sha1Update_1414D0A30 const g_0000000141716768[];   // 0x0000000141716768
extern const unsigned char g_00000001416D30D0[];   // 0x00000001416D30D0

// 0x00000001414D0A30
void sub_00000001414D0A30(unsigned int* pDigest, const void* pData, unsigned long long nSize)
{
    Sha1_1414D0A30 tContext;
    tContext.nHeader = 0xFFFFFFFFFFFFFFFFull;
    int nImpl = sub_00000001412C4660() != false ? 1 : 0;
    tContext.nBitCount = 0;
    tContext.aState[0] = 0x67452301;
    tContext.aState[1] = 0xEFCDAB89;
    tContext.aState[3] = 0x10325476;
    tContext.aState[2] = 0x98BADCFE;
    tContext.nImpl = nImpl;
    tContext.aState[4] = 0xC3D2E1F0;
    g_0000000141716768[nImpl](&tContext, pData, nSize);
    unsigned long long nBitCount = tContext.nBitCount;
    unsigned long long nLength = _byteswap_uint64(nBitCount);
    g_0000000141716768[tContext.nImpl](&tContext, g_00000001416D30D0, ((0xFFFFFFFFFFFFFFF7ull - (nBitCount >> 3)) & 0x3F) + 1);
    g_0000000141716768[tContext.nImpl](&tContext, &nLength, 8);
    for (int i = 0; i < 5; ++i)
        pDigest[i] = _byteswap_ulong(tContext.aState[i]);
}
