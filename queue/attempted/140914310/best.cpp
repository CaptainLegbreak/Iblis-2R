// A string-keyed hash map's insert of a {string, counted handle} value: finds the key in its bucket (size-checked
// memcmp compare); when absent, appends a node holding a copy of the string and the handle (the handle's count is
// taken only while the object lives), then grows past the load factor. Returns {node, bucket, buckets end, inserted}.
#include <string.h>
#include <new>
#include <intrin.h>
typedef unsigned long long uint64_t;
struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};
DamageAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs FreeType prototype; this unit spells the record types its own way

uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860

struct Hash_1405BBDA0;
void sub_0000000140086D30(Hash_1405BBDA0* pHash, unsigned long long nBuckets);   // 0x0000000140086D30
bool sub_0000000140086120(Hash_1405BBDA0* pHash);   // 0x0000000140086120

struct String_1404D4AF0;
struct StringView_1404D4AF0;
String_1404D4AF0* sub_00000001404D4AF0(String_1404D4AF0* pString, const StringView_1404D4AF0* pSource);   // 0x00000001404D4AF0

struct RefCount_140914310
{
    void* pVtbl;                            // 0x00
    long volatile nUses;                    // 0x08
    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};
struct Handle_140914310
{
    void* p;                                // 0x00
    RefCount_140914310* pRefCount;          // 0x08
    Handle_140914310(const Handle_140914310& tOther) : p(tOther.p), pRefCount(tOther.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            p = nullptr;
    }
};

struct Key_140914310
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    char aRest[0x88];                       // 0x10
};
struct Value_140914310
{
    Key_140914310 tKey;                     // 0x00
    Handle_140914310 tHandle;               // 0x98
};
struct Node_140914310
{
    Node_140914310* pNext;                  // 0x00
    Key_140914310 tKey;                     // 0x08
    Handle_140914310 tHandle;               // 0xA0
};
struct Map_140914310
{
    unsigned long long nBucketCount;        // 0x00
    Node_140914310** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
struct InsertResult_140914310
{
    Node_140914310* pNode;                  // 0x00
    Node_140914310** ppBucket;              // 0x08
    Node_140914310** ppEnd;                 // 0x10
    bool bInserted;                         // 0x18
};

inline int Compare_140914310(const Key_140914310& rA, const Key_140914310& rB)
{
    const unsigned long long nA = rA.nSize;
    const unsigned long long nB = rB.nSize;
    const unsigned long long n = nB < nA ? nB : nA;
    if (n)
    {
        const int nResult = memcmp(rA.pData, rB.pData, n);
        if (nResult)
            return nResult;
    }
    return (int)(nA - nB);
}

// 0x0000000140914310
InsertResult_140914310* sub_0000000140914310(Map_140914310* pMap, InsertResult_140914310* pResult, const Value_140914310* pValue)
{
    const uint64_t nHash = sub_0000000140064860(pValue->tKey.pData, pValue->tKey.nSize);
    Node_140914310** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
    {
        sub_0000000140086D30(reinterpret_cast<Hash_1405BBDA0*>(pMap), pMap->nBucketCount);
        ppBuckets = pMap->ppBuckets;
    }
    Node_140914310** ppBucket = &ppBuckets[(pMap->nBucketCount - 1) & nHash];
    Node_140914310** ppLink = ppBucket;
    for (Node_140914310* p = *ppBucket; p; p = p->pNext)
    {
        if (Compare_140914310(pValue->tKey, p->tKey) == 0)
            break;
        ppLink = &p->pNext;
    }
    if (Node_140914310* pFound = *ppLink)
    {
        pResult->pNode = pFound;
        pResult->ppBucket = ppBucket;
        pResult->ppEnd = ppBuckets + pMap->nBucketCount;
        pResult->bInserted = false;
        return pResult;
    }
    DamageAllocator* pAllocator = sub_0000000140BB4BD0();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    Node_140914310* pNode = static_cast<Node_140914310*>(pfAlloc(pAllocator, sizeof(Node_140914310), 16));
    pNode->pNext = nullptr;
    sub_00000001404D4AF0(reinterpret_cast<String_1404D4AF0*>(&pNode->tKey), reinterpret_cast<const StringView_1404D4AF0*>(&pValue->tKey));
    new (&pNode->tHandle) Handle_140914310(pValue->tHandle);
    *ppLink = pNode;
    ++pMap->nSize;
    if (sub_0000000140086120(reinterpret_cast<Hash_1405BBDA0*>(pMap)))
        ppBucket = &pMap->ppBuckets[(pMap->nBucketCount - 1) & nHash];
    pResult->pNode = pNode;
    pResult->ppBucket = ppBucket;
    pResult->ppEnd = pMap->ppBuckets + pMap->nBucketCount;
    pResult->bInserted = true;
    return pResult;
}
