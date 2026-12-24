// iblis: std:c++17
#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A named block of nCount items of nSize bytes, which follow the header.
struct Block_14075E5B0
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

inline unsigned long long Length_14075E5B0(const char* sz, unsigned long long nMax)
{
    const char* p = sz;
    for (const char* pEnd = sz + nMax; p < pEnd && *p; ++p)
        ;
    return p - sz;
}
inline void CopyName_14075E5B0(char* szDest, unsigned long long nDest, const char* szSource)
{
    unsigned long long nLength = Length_14075E5B0(szSource, nDest);
    unsigned long long nMax = nDest - 1;
    if (nLength < nMax)
        nMax = nLength;
    memcpy(szDest, szSource, nMax);
    szDest[nMax] = 0;
}

// Allocates the block and its items in one piece.
// 0x000000014075E5B0
Block_14075E5B0* sub_000000014075E5B0(const char* szName, int nItemSize, int nItems)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    Block_14075E5B0* pBlock = (Block_14075E5B0*)pAllocator->Allocate(nItemSize * nItems + sizeof(Block_14075E5B0), 16);
    *pBlock = {};
    CopyName_14075E5B0(pBlock->szName, sizeof(pBlock->szName), szName);
    pBlock->nItemSize = nItemSize;
    pBlock->nItems = nItems;
    pBlock->nUsed = 0;
    pBlock->pData = (unsigned char*)(pBlock + 1);
    return pBlock;
}
