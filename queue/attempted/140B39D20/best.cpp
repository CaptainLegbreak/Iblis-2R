// 0x0000000140B39D20  finish a download request: log and keep the error, or copy the data out and free the buffer
#include <string.h>

void sub_0000000140BC60B0(char* szOut, unsigned long long nOutSize, const unsigned char* pBytes, unsigned long long nBytes);   // 0x0000000140BC60B0
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140B325F0(void* pHeap, void* pMemory);   // 0x0000000140B325F0
extern const char* const g_0000000141D1C640[];   // 0x0000000141D1C640

struct Owner_140B39D20
{
    char unk0x00[0x890];
    char tHeap[1];                          // 0x890
};

struct Download_140B39D20
{
    char unk0x00[0x10];
    Owner_140B39D20* pOwner;                // 0x10
    char unk0x18[0x38];
    unsigned char nState;                   // 0x50
    char unk0x51[7];
    unsigned char aKey[0x10];               // 0x58
    char unk0x68[4];
    unsigned char aContentKey[0x10];        // 0x6C
    char unk0x7C[0x1C];
    char* pDest;                            // 0x98
    char unk0xA0[4];
    unsigned int nOffset;                   // 0xA4
    unsigned int nSize;                     // 0xA8
    char unk0xAC[0x24];
    char* pBuffer;                          // 0xD0
    char unk0xD8[0x14];
    unsigned int nBase;                     // 0xEC
    char unk0xF0[0x128];
    unsigned char nError;                   // 0x218
};

// 0x0000000140B39D20
unsigned char sub_0000000140B39D20(Download_140B39D20* p)
{
    p->nState = 0x10;
    if (p->nError)
    {
        char szKey[0x21];
        char szContentKey[0x21];
        sub_0000000140BC60B0(szKey, sizeof(szKey), p->aKey, sizeof(p->aKey));
        sub_0000000140BC60B0(szContentKey, sizeof(szContentKey), p->aContentKey, sizeof(p->aContentKey));
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to download missing data for target '%s|%s'. Error(%u) : %s",
                             szKey, szContentKey, (unsigned int)p->nError, g_0000000141D1C640[p->nError]);
        if (p->nError != 0xB && p->nError != 0xA)
            p->nError = 7;
        return p->nError;
    }
    if (p->pBuffer != p->pDest)
    {
        memcpy(p->pDest, p->pBuffer + (unsigned int)(p->nOffset - p->nBase), p->nSize);
        sub_0000000140B325F0(p->pOwner->tHeap, p->pBuffer);
        p->pBuffer = nullptr;
    }
    return 0;
}
