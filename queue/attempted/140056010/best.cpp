#include <initializer_list>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorSlots
{
    void* pfSlot0;
    void* (*pfAllocate)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
};
// Reads the slot first, then calls it.
inline void* Allocate16(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorSlots**>(pAllocator))->pfAllocate;
    return pfAllocate(pAllocator, nSize, 16);
}
struct IntPair_140056010
{
    int nKey;                               // 0x00
    int nValue;                             // 0x04
};
struct Node_140056010
{
    Node_140056010* pNext;                  // 0x00
    IntPair_140056010 tPair;                // 0x08
};
struct BlzIntHashTable
{
    unsigned long long nBucketCount;        // 0x00
    Node_140056010** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
extern BlzIntHashTable g_0000000141D23CE8;   // 0x0000000141D23CE8
void sub_0000000140D647B0(BlzIntHashTable* pUnused, unsigned long long nRequested);   // 0x0000000140D647B0
void sub_00000001415D8000();   // 0x00000001415D8000
extern "C" int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C

inline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
inline Node_140056010** FindLink(Node_140056010** ppLink, const int& nKey)
{
    for (Node_140056010* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->tPair.nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}
// Adds a pair unless its key is there. The table grows when it gets too full.
inline void Insert(const IntPair_140056010& tPair)
{
    const unsigned long long nHash = HashKey(tPair.nKey);
    if (!g_0000000141D23CE8.ppBuckets)
        sub_0000000140D647B0(nullptr, g_0000000141D23CE8.nBucketCount);
    Node_140056010** ppLink = FindLink(&g_0000000141D23CE8.ppBuckets[nHash & (g_0000000141D23CE8.nBucketCount - 1)], tPair.nKey);
    if (*ppLink)
        return;
    Node_140056010* pNode = (Node_140056010*)Allocate16(sizeof(Node_140056010));
    pNode->pNext = nullptr;
    pNode->tPair = tPair;
    *ppLink = pNode;
    ++g_0000000141D23CE8.nSize;
    if ((float)g_0000000141D23CE8.nSize / (float)g_0000000141D23CE8.nBucketCount > g_0000000141D23CE8.fMaxLoadFactor)
        sub_0000000140D647B0(nullptr, g_0000000141D23CE8.nBucketCount * 2);
}

inline void InsertAll(std::initializer_list<IntPair_140056010> tPairs)
{
    for (const IntPair_140056010& tPair : tPairs)
        Insert(tPair);
}

// Fills a global map from a list of pairs at start-up (the compiler's dynamic initializer of the map).
// 0x0000000140056010
void sub_0000000140056010()
{
    InsertAll({ { 0, 18 }, { 1, 22 }, { 2, 7 }, { 3, 9 }, { 4, 10 }, { 5, 16 }, { 6, 17 } });
    atexit(sub_00000001415D8000);
}
