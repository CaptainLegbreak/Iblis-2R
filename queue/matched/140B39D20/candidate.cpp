#include <string.h>
// Known code of a callee: like the image's link step, the compiler then knows which registers it leaves alone.
namespace Known_140BC60B0
{
extern const char g_00000001416A9258[];   // 0x00000001416A9258

// Writes bytes as lower-case hex text (an empty text when they do not fit) and returns the length that all of them need.
// 0x0000000140BC60B0
static __declspec(noinline) long long sub_0000000140BC60B0(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize)
{
    unsigned long long nNeeded = nSize * 2;
    if (szOut && nCapacity)
    {
        char* pOut = szOut;
        char* const pEnd = szOut + nCapacity - 1;
        long long i = 0;
        while (pOut < pEnd)
        {
            if (i >= nSize || pEnd - pOut < 2)
                break;
            *pOut++ = g_00000001416A9258[pSource[i] >> 4];
            *pOut++ = g_00000001416A9258[pSource[i] & 0xF];
            ++i;
        }
        if (pOut != szOut + nNeeded)
            *szOut = 0;
        else
            *pOut = 0;
    }
    return nNeeded;
}
}

// 0x0000000140B39D20  finish a download request: log and keep the error, or copy the data out and free the buffer

void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140B325F0(void* pHeap, void* pMemory);   // 0x0000000140B325F0
// iblis: differs this unit's own types for the same values
extern const char* g_0000000141D1C640[];   // 0x0000000141D1C640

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
        Known_140BC60B0::sub_0000000140BC60B0((char*)szKey, (unsigned long long)sizeof(szKey), (const unsigned char*)p->aKey, (unsigned long long)sizeof(p->aKey));
        Known_140BC60B0::sub_0000000140BC60B0((char*)szContentKey, (unsigned long long)sizeof(szContentKey), (const unsigned char*)p->aContentKey, (unsigned long long)sizeof(p->aContentKey));
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to download missing data for target '%s|%s'. Error(%u) : %s",
                             szKey, szContentKey, (unsigned int)p->nError, ((const char* const*)g_0000000141D1C640)[p->nError]);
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
