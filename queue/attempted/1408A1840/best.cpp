// Blizzard chained hash map: finds the value for a signed 16-bit key, adding a zeroed one when it is missing.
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
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Q { void* p; void Clear() { p = nullptr; } };
struct Value_1408A1840
{
    unsigned long long n00 = 0;                     // +0x00
    int n08;                                        // +0x08
    short n0C = 0;                                  // +0x0C
    int n10 = 0;                                    // +0x10
    unsigned long long n18 = 0;                     // +0x18
    unsigned long long n20 = 0;                     // +0x20
    void Init2() { n0C = 0; n10 = 0; n18 = 0; n20 = 0; }
    void Init3() { n10 = 0; n18 = 0; n20 = 0; }
    void Init4() { n00 = 0; n0C = 0; n10 = 0; struct P { unsigned long long a, b; }; *(P*)&n18 = P{}; }
    void Init5() { reinterpret_cast<Q*>(this)->Clear(); n0C = 0; n10 = 0; n18 = 0; n20 = 0; }
    void Init6() { *reinterpret_cast<int*>(&n00) = 0; reinterpret_cast<int*>(&n00)[1] = 0; n0C = 0; n10 = 0; n18 = 0; n20 = 0; }
    void Init7() { reinterpret_cast<float*>(&n00)[0] = 0; reinterpret_cast<float*>(&n00)[1] = 0; n0C = 0; n10 = 0; n18 = 0; n20 = 0; }
    void Init() { n00 = 0; n0C = 0; n10 = 0; n18 = 0; n20 = 0; }
};

struct Node_1408A1840
{
    Node_1408A1840* pNext;                 // +0x00
    int nKey;                                       // +0x08
    Value_1408A1840 tValue;                         // +0x10
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;                // +0x00
    Node_1408A1840** ppBuckets;            // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
void sub_0000000140086A40_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested);   // 0x0000000140086A40

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
inline void Clear(unsigned long long* p) { *p = 0; }
struct BlkI { void* a; int b; short c; };
struct BlkJ { int a; void* b; };
struct Blk { unsigned long long a, b; };
struct Blk2 { Blk a, b; };
struct Blk3 { Blk a, b; unsigned long long c; };

static __forceinline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

static __forceinline bool RehashIfFull(BlzIntHashTable* pMap)
{
    if ((float)pMap->nSize / (float)pMap->nBucketCount > pMap->fMaxLoadFactor)
    {
        sub_0000000140086A40_Rehash(pMap, pMap->nBucketCount * 2);
        return true;
    }
    return false;
}

inline Node_1408A1840** FindLink(Node_1408A1840** ppLink, int nKey)
{
    Node_1408A1840* pNode = *ppLink;
    while (pNode)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
        pNode = *ppLink;
    }
    return ppLink;
}

inline Node_1408A1840* GetNode(BlzIntHashTable* pMap, const int* pKey)
{
    if (!pMap->ppBuckets)
        sub_0000000140086A40_Rehash(pMap, pMap->nBucketCount);
    Node_1408A1840** ppBucket = &pMap->ppBuckets[HashKey(*pKey) & (pMap->nBucketCount - 1)];
    Node_1408A1840** ppLink = FindLink(ppBucket, *pKey);
    if (!*ppLink)
    {
        DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140B3AC60());
        void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
        Node_1408A1840* pNode = static_cast<Node_1408A1840*>(pfAlloc(pAllocator, sizeof(Node_1408A1840), 16));
        pNode->pNext = *ppBucket;
        pNode->nKey = *pKey;
        memset(&pNode->tValue.n00, 0, 16);
        memset(&pNode->tValue.n10, 0, 16);
        pNode->tValue.Init();
        *ppBucket = pNode;
        ++pMap->nSize;
        RehashIfFull(pMap);
        return pNode;
    }
    return *ppLink;
}

// 0x00000001408A1840
Value_1408A1840* sub_00000001408A1840(BlzIntHashTable* pMap, const int* pKey)
{
    return &GetNode(pMap, pKey)->tValue;
}
