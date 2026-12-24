#include <intrin.h>
#pragma pack(push, 1)
struct Key_0000000140B6D080
{
    unsigned long long nId;                 // 0x00
    unsigned char nType;                    // 0x08
};
#pragma pack(pop)
struct Entry_0000000140B6D080
{
    Key_0000000140B6D080 key;               // 0x00
    char pad09[3];
    unsigned int nNode;                     // 0x0C
};
struct Table_0000000140B6D080
{
    int* pBuckets;                          // 0x00
    Entry_0000000140B6D080* pEntries;       // 0x08
    int* pNext;                             // 0x10
    char unk18[8];
    unsigned int nBuckets;                  // 0x20
};
int sub_0000000140B6D080(Table_0000000140B6D080* pTable, const Key_0000000140B6D080* pKey, unsigned int nBucket);   // 0x0000000140B6D080
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Node_140B6B230
{
    unsigned int nPrev;                     // 0x00
    unsigned int nNext;                     // 0x04
    char unk08[0x14 - 0x08];
};
struct Header_140B6B230
{
    char unk00[3];
    unsigned char bDirty;                   // 0x03
    char unk04[0x14 - 0x04];
    unsigned int nHead;                     // 0x14
    unsigned int nTail;                     // 0x18
    Node_140B6B230 aNodes[1];               // 0x1C
};
struct SpinLock_140B6B230
{
    void* volatile pOwner;                  // 0x00
    __forceinline void Lock()
    {
        while (_InterlockedExchangePointer(&pOwner, (void*)&pOwner))
        {
            do
                _mm_pause();
            while (pOwner);
        }
    }
    __forceinline void Unlock() { pOwner = nullptr; }
};
struct Lru_140B6B230
{
    char unk00[0x28];
    Header_140B6B230* pHeader;              // 0x28
    char unk30[0x40 - 0x30];
    unsigned long long nUsed;               // 0x40
    unsigned long long nFree;               // 0x48
    Table_0000000140B6D080 tTable;          // 0x50
    char unk78[8];
    SpinLock_140B6B230 tLock;               // 0x80
    char unk88[8];
    bool bClosed;                           // 0x90
    bool bFailed;                           // 0x91

    void sub_0000000140B6C9E0(const Key_0000000140B6D080* pKey);   // 0x0000000140B6C9E0
    void sub_0000000140B6B230(const Key_0000000140B6D080* pKey, unsigned int nSize);
};
__forceinline Entry_0000000140B6D080* Find(Table_0000000140B6D080* pTable, const Key_0000000140B6D080* pKey, unsigned int nBucket)
{
    int nIndex = sub_0000000140B6D080(pTable, pKey, nBucket);
    return nIndex == -1 ? nullptr : &pTable->pEntries[(unsigned int)nIndex];
}
__forceinline const unsigned long long& Min(const unsigned long long& a, const unsigned long long& b) { return b < a ? b : a; }
__forceinline void Touch(Header_140B6B230* pHeader, Table_0000000140B6D080* pTable, const Key_0000000140B6D080* pKey, unsigned int nBucket)
{
    Entry_0000000140B6D080* pEntry = Find(pTable, pKey, nBucket);
    if (!pEntry)
    {
        sub_0000000140BD1C10("cascLRU", 4, "<>", 0, "Expected `key` inside lru map during update.");
        return;
    }
    if (pHeader->nHead == pEntry->nNode)
        return;
    Node_140B6B230* pNode = &pHeader->aNodes[pEntry->nNode];
    const unsigned int nNext = pNode->nNext;
    const unsigned int nPrev = pNode->nPrev;
    pHeader->aNodes[nNext].nPrev = nPrev;
    if (nPrev != -1)
        pHeader->aNodes[nPrev].nNext = nNext;
    else
        pHeader->nTail = nNext;
    const unsigned int nHead = pHeader->nHead;
    pNode->nPrev = nHead;
    pHeader->nHead = pEntry->nNode;
    pHeader->aNodes[nHead].nNext = pEntry->nNode;
    pNode->nNext = -1;
}

// 0x0000000140B6B230
void Lru_140B6B230::sub_0000000140B6B230(const Key_0000000140B6D080* pKey, unsigned int nSize)
{
    Key_0000000140B6D080 tKey = *pKey;
    tLock.Lock();
    if (!bFailed && !bClosed)
    {
        Table_0000000140B6D080* pTable = &tTable;
        const unsigned int nBucket = (pTable->nBuckets - 1) & (unsigned int)tKey.nId;
        if (sub_0000000140B6D080(pTable, &tKey, nBucket) != -1)
            Touch(pHeader, pTable, &tKey, nBucket);
        else
        {
            sub_0000000140B6C9E0(&tKey);
            nUsed += nSize;
            nFree -= Min(nSize, nFree);
            pHeader->bDirty = 0;
        }
    }
    tLock.Unlock();
}
