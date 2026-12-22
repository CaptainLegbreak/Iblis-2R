// iblis: std:c++17
#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A named block of nCount items of nSize bytes, which follow the header.
struct Block_1407CF4F0
{
    char szName[0x100];                     // 0x000
    int nItemSize;                          // 0x100
    int nItems;                             // 0x104
    int nUsed;                              // 0x108
    int nUnk10C;                            // 0x10C
    void* pUnk110;                          // 0x110
    void* pUnk118;                          // 0x118
    unsigned char* pData;                   // 0x120
};

inline unsigned long long Length_1407CF4F0(const char* sz, unsigned long long nMax)
{
    const char* p = sz;
    for (const char* pEnd = sz + nMax; p < pEnd && *p; ++p)
        ;
    return p - sz;
}
inline void CopyName_1407CF4F0(char* szDest, unsigned long long nDest, const char* szSource)
{
    unsigned long long nLength = Length_1407CF4F0(szSource, nDest);
    unsigned long long nMax = nDest - 1;
    if (nLength < nMax)
        nMax = nLength;
    memcpy(szDest, szSource, nMax);
    szDest[nMax] = 0;
}

// Allocates the block and its items in one piece.
// 0x00000001407CF4F0
Block_1407CF4F0* sub_00000001407CF4F0(const char* szName, int nItemSize, int nItems)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    Block_1407CF4F0* pBlock = (Block_1407CF4F0*)pAllocator->Allocate(nItemSize * nItems + sizeof(Block_1407CF4F0), 16);
    *pBlock = {};
    CopyName_1407CF4F0(pBlock->szName, sizeof(pBlock->szName), szName);
    pBlock->nItemSize = nItemSize;
    pBlock->nItems = nItems;
    pBlock->nUsed = 0;
    pBlock->pData = (unsigned char*)(pBlock + 1);
    return pBlock;
}
