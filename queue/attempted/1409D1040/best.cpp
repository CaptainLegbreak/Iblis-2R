// Flushes a hash map's nodes: the free list taken over from the pending list, then every node's pending entries
// appended to its entry array and the pending count cleared.
#include <new>
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

typedef void* Entry_1409C6AE0;

struct Gap_1409C6AE0
{
    Entry_1409C6AE0* pFirst;                        // 0x00
    Entry_1409C6AE0* pAssign;                       // 0x08
    Entry_1409C6AE0* pLast;                         // 0x10
};

struct Vector_1409C6AE0
{
    Entry_1409C6AE0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Gap_1409C6AE0 InsertGap(Entry_1409C6AE0* pPosition, unsigned long long n);   // 0x00000001409C6AE0

    static Entry_1409C6AE0* Copy(const Entry_1409C6AE0* pFirst, const Entry_1409C6AE0* pLast, Entry_1409C6AE0* pTo)
    {
        unsigned long long nBytes = (const char*)pLast - (const char*)pFirst;
        memcpy(pTo, pFirst, nBytes / sizeof(Entry_1409C6AE0) * sizeof(Entry_1409C6AE0));
        return pTo + nBytes / sizeof(Entry_1409C6AE0);
    }
    void Append(const Entry_1409C6AE0* p, const Entry_1409C6AE0* pEnd)
    {
        Gap_1409C6AE0 tGap = InsertGap(pData + nSize, pEnd - p);
        unsigned long long nAssign = tGap.pAssign - tGap.pFirst;
        if (nAssign)
        {
            Copy(p, p + nAssign, tGap.pFirst);
            p += nAssign;
        }
        for (Entry_1409C6AE0* q = tGap.pAssign; p != pEnd; ++p, ++q)
            new (q) Entry_1409C6AE0(*p);
    }
};

struct Node_1409D1040
{
    Node_1409D1040* pNext;                  // 0x00
    char unk0x08[8];
    Vector_1409C6AE0 tEntries;              // 0x10
    Entry_1409C6AE0* pPending;              // 0x28
    unsigned long long nPending;            // 0x30
};

struct Map_1409D1040
{
    char unk0x00[0x18];
    Node_1409D1040* pFree;                  // 0x18
    Node_1409D1040* pRecycled;              // 0x20
    unsigned long long nBuckets;            // 0x28
    Node_1409D1040** ppBuckets;             // 0x30
};

struct Iterator_1409D1040
{
    Node_1409D1040** ppBucket;
    Node_1409D1040** ppEnd;
    Node_1409D1040* pNode;

    void Next()
    {
        if (pNode)
            pNode = pNode->pNext;
        while (!pNode && ++ppBucket < ppEnd)
            pNode = *ppBucket;
    }
};

// 0x00000001409D1040
void sub_00000001409D1040(void* pUnused, Map_1409D1040* pMap)
{
    while (Node_1409D1040* pNode = pMap->pRecycled)
    {
        pMap->pRecycled = pNode->pNext;
        pNode->pNext = pMap->pFree;
        pMap->pFree = pNode;
    }
    Node_1409D1040** ppBucket = pMap->ppBuckets;
    if (!ppBucket)
        return;
    Iterator_1409D1040 it;
    it.ppBucket = ppBucket;
    it.ppEnd = ppBucket + pMap->nBuckets;
    it.pNode = *ppBucket;
    if (!it.pNode)
    {
        while (++it.ppBucket < it.ppEnd && !(it.pNode = *it.ppBucket))
            ;
        if (!it.pNode)
            return;
    }
    do
    {
        Node_1409D1040* pNode = it.pNode;
        pNode->tEntries.Append(pNode->pPending, pNode->pPending + pNode->nPending);
        pNode->nPending = 0;
        it.Next();
    } while (it.pNode);
}
