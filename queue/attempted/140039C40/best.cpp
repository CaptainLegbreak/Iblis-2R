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
struct IntPair_140039C40
{
    int nKey;                               // 0x00
    int nValue;                             // 0x04
};
struct Node_140039C40
{
    Node_140039C40* pNext;                  // 0x00
    IntPair_140039C40 tPair;                // 0x08
};
struct BlzIntHashTable
{
    unsigned long long nBucketCount;        // 0x00
    Node_140039C40** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
extern BlzIntHashTable g_0000000141A89278;   // 0x0000000141A89278
void sub_00000001406D6720(BlzIntHashTable* pUnused, unsigned long long nRequested);   // 0x00000001406D6720
void sub_00000001415B9190();   // 0x00000001415B9190
extern "C" int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C

inline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
inline Node_140039C40** FindLink(Node_140039C40** ppLink, const int& nKey)
{
    for (Node_140039C40* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->tPair.nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}
// Adds a pair unless its key is there. The table grows when it gets too full.
inline void Insert(const IntPair_140039C40& tPair)
{
    const unsigned long long nHash = HashKey(tPair.nKey);
    if (!g_0000000141A89278.ppBuckets)
        sub_00000001406D6720(nullptr, g_0000000141A89278.nBucketCount);
    Node_140039C40** ppLink = FindLink(&g_0000000141A89278.ppBuckets[nHash & (g_0000000141A89278.nBucketCount - 1)], tPair.nKey);
    if (*ppLink)
        return;
    Node_140039C40* pNode = (Node_140039C40*)Allocate16(sizeof(Node_140039C40));
    pNode->pNext = nullptr;
    pNode->tPair = tPair;
    *ppLink = pNode;
    ++g_0000000141A89278.nSize;
    if ((float)g_0000000141A89278.nSize / (float)g_0000000141A89278.nBucketCount > g_0000000141A89278.fMaxLoadFactor)
        sub_00000001406D6720(nullptr, g_0000000141A89278.nBucketCount * 2);
}

inline void InsertAll(std::initializer_list<IntPair_140039C40> tPairs)
{
    for (const IntPair_140039C40& tPair : tPairs)
        Insert(tPair);
}

// Fills a global map from a list of pairs at start-up (the compiler's dynamic initializer of the map).
// 0x0000000140039C40
void sub_0000000140039C40()
{
    InsertAll({
        { 57363, 0 }, { 57364, 23 }, { 57365, 1 }, { 57366, 2 }, { 57367, 3 }, { 57368, 4 },
        { 57369, 5 }, { 57370, 6 }, { 57371, 7 }, { 57372, 8 }, { 57373, 9 }, { 57374, 10 },
        { 57375, 11 }, { 57376, 12 }, { 57377, 13 }, { 57378, 14 }, { 57379, 15 }, { 57380, 16 },
        { 57381, 17 }, { 57382, 18 }, { 57383, 19 }, { 57384, 20 }, { 57385, 21 }, { 57386, 22 },
    });
    atexit(sub_00000001415B9190);
}
