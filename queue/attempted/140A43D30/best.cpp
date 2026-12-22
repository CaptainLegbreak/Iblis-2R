// Flushes a hash map's nodes: the free list taken over from the pending list, then every node's pending entries
// appended to its entry array and the pending count cleared.
#include <new>
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

typedef void* Entry_140A397D0;

struct Gap_140A397D0
{
    Entry_140A397D0* pFirst;                        // 0x00
    Entry_140A397D0* pAssign;                       // 0x08
    Entry_140A397D0* pLast;                         // 0x10
};

struct Vector_140A397D0
{
    Entry_140A397D0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Gap_140A397D0 InsertGap(Entry_140A397D0* pPosition, unsigned long long n);   // 0x0000000140A397D0

    static Entry_140A397D0* Copy(const Entry_140A397D0* pFirst, const Entry_140A397D0* pLast, Entry_140A397D0* pTo)
    {
        unsigned long long nBytes = (const char*)pLast - (const char*)pFirst;
        memcpy(pTo, pFirst, nBytes / sizeof(Entry_140A397D0) * sizeof(Entry_140A397D0));
        return pTo + nBytes / sizeof(Entry_140A397D0);
    }
    void Append(const Entry_140A397D0* p, const Entry_140A397D0* pEnd)
    {
        Gap_140A397D0 tGap = InsertGap(pData + nSize, pEnd - p);
        unsigned long long nAssign = tGap.pAssign - tGap.pFirst;
        if (nAssign)
        {
            Copy(p, p + nAssign, tGap.pFirst);
            p += nAssign;
        }
        for (Entry_140A397D0* q = tGap.pAssign; p != pEnd; ++p, ++q)
            new (q) Entry_140A397D0(*p);
    }
};

struct Node_140A43D30
{
    Node_140A43D30* pNext;                  // 0x00
    char unk0x08[8];
    Vector_140A397D0 tEntries;              // 0x10
    Entry_140A397D0* pPending;              // 0x28
    unsigned long long nPending;            // 0x30
};

struct Map_140A43D30
{
    char unk0x00[0x18];
    Node_140A43D30* pFree;                  // 0x18
    Node_140A43D30* pRecycled;              // 0x20
    unsigned long long nBuckets;            // 0x28
    Node_140A43D30** ppBuckets;             // 0x30
};

struct Iterator_140A43D30
{
    Node_140A43D30** ppBucket;
    Node_140A43D30** ppEnd;
    Node_140A43D30* pNode;

    void Next()
    {
        if (pNode)
            pNode = pNode->pNext;
        while (!pNode && ++ppBucket < ppEnd)
            pNode = *ppBucket;
    }
};

// 0x0000000140A43D30
void sub_0000000140A43D30(void* pUnused, Map_140A43D30* pMap)
{
    while (Node_140A43D30* pNode = pMap->pRecycled)
    {
        pMap->pRecycled = pNode->pNext;
        pNode->pNext = pMap->pFree;
        pMap->pFree = pNode;
    }
    Node_140A43D30** ppBucket = pMap->ppBuckets;
    if (!ppBucket)
        return;
    Iterator_140A43D30 it;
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
        Node_140A43D30* pNode = it.pNode;
        pNode->tEntries.Append(pNode->pPending, pNode->pPending + pNode->nPending);
        pNode->nPending = 0;
        it.Next();
    } while (it.pNode);
}
