#include "D2Assert.h"

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" unsigned long long __cdecl strlen(const char* pString);
extern "C" char* __cdecl _strlwr(char* pString);
#pragma intrinsic(strlen)

unsigned sub_0000000140BD20F0(const unsigned char* text, unsigned char flags);   // 0x0000000140BD20F0

struct Node_1400DDA50
{
    Node_1400DDA50* pNext;                  // 0x00
    char unk0x08[8];
    unsigned int aName[2];                  // 0x10  the name's first 8 bytes
};

struct Table_1400DDA50
{
    char unk0x00[0x18];
    Node_1400DDA50* aBuckets[0x200];        // 0x18

    Node_1400DDA50* Find(const char* szPath);
};

// Copies at most nCount characters, stopping at the end of the text, into a buffer of nSize, and ends it.
template <unsigned long long nSize>
__forceinline void CopyName(char (&szTo)[nSize], const char* szFrom, unsigned long long nCount)
{
    const char* p = szFrom;
    for (; p < szFrom + nCount && *p; ++p)
        ;
    unsigned long long n = p - szFrom;
    if (n > nSize - 1)
        n = nSize - 1;
    memcpy(szTo, szFrom, n);
    szTo[n] = 0;
}

// Finds the entry for a file: its name without folder or extension, in lower case and at most 7 characters, hashed
// into 512 buckets and compared by its first 8 bytes.
// 0x00000001400DDA50
Node_1400DDA50* Table_1400DDA50::Find(const char* szPath)
{
    char szName[0x104];
    memset(szName, 0, sizeof(szName));
    unsigned long long nLength = strlen(szPath);
    if (nLength >= 4 && szPath[nLength - 4] == '.')
    {
        const char* p = &szPath[nLength - 4];
        const char* szStart;
        int nCount = 0;
        do
        {
            szStart = p;
            ++nCount;
            --p;
        } while (*p != '\\');
        nLength = nCount - 1;
        CopyName(szName, szStart, nLength);
    }
    else
        CopyName(szName, szPath, nLength);
    szName[nLength] = 0;
    _strlwr(szName);
    D2_ASSERT(strlen(szName) < 8);
    const unsigned int nHash = sub_0000000140BD20F0((const unsigned char*)szName, 1);
    const unsigned long long nBucket = (((((((unsigned long long)nHash >> 8) ^ nHash) >> 8) ^ nHash) >> 8) & 0x1FF) ^ (nHash & 0x1FF);
    for (Node_1400DDA50* pNode = aBuckets[nBucket]; pNode; pNode = pNode->pNext)
    {
        if (pNode->aName[0] == ((unsigned int*)szName)[0] && pNode->aName[1] == ((unsigned int*)szName)[1])
            return pNode;
    }
    return nullptr;
}
