#include <initializer_list>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct AllocatorSlots
{
    void* pfSlot0;
    void* (*pfAllocate)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
};
// Reads the slot first, then calls it.
inline void* Allocate16(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorSlots**>(pAllocator))->pfAllocate;
    return pfAllocate(pAllocator, nSize, 16);
}
struct IntPair_140039B90
{
    int nKey;                               // 0x00
    int nValue;                             // 0x04
};
struct Node_140039B90
{
    Node_140039B90* pNext;                  // 0x00
    IntPair_140039B90 tPair;                // 0x08
};
struct BlzIntHashTable
{
    unsigned long long nBucketCount;        // 0x00
    Node_140039B90** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
extern BlzIntHashTable g_000000014199A078;   // 0x000000014199A078
void sub_0000000140666AF0(BlzIntHashTable* pUnused, unsigned long long nRequested);   // 0x0000000140666AF0
void sub_000000014152AA20();   // 0x000000014152AA20
extern "C" int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC

inline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
inline Node_140039B90** FindLink(Node_140039B90** ppLink, const int& nKey)
{
    for (Node_140039B90* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->tPair.nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}
// Adds a pair unless its key is there. The table grows when it gets too full.
inline void Insert(const IntPair_140039B90& tPair)
{
    const unsigned long long nHash = HashKey(tPair.nKey);
    if (!g_000000014199A078.ppBuckets)
        sub_0000000140666AF0(nullptr, g_000000014199A078.nBucketCount);
    Node_140039B90** ppLink = FindLink(&g_000000014199A078.ppBuckets[nHash & (g_000000014199A078.nBucketCount - 1)], tPair.nKey);
    if (*ppLink)
        return;
    Node_140039B90* pNode = (Node_140039B90*)Allocate16(sizeof(Node_140039B90));
    pNode->pNext = nullptr;
    pNode->tPair = tPair;
    *ppLink = pNode;
    ++g_000000014199A078.nSize;
    if ((float)g_000000014199A078.nSize / (float)g_000000014199A078.nBucketCount > g_000000014199A078.fMaxLoadFactor)
        sub_0000000140666AF0(nullptr, g_000000014199A078.nBucketCount * 2);
}

inline void InsertAll(std::initializer_list<IntPair_140039B90> tPairs)
{
    for (const IntPair_140039B90& tPair : tPairs)
        Insert(tPair);
}

// Fills a global map from a list of pairs at start-up (the compiler's dynamic initializer of the map).
// 0x0000000140039B90
void sub_0000000140039B90()
{
    InsertAll({
        { 57363, 0 }, { 57364, 23 }, { 57365, 1 }, { 57366, 2 }, { 57367, 3 }, { 57368, 4 },
        { 57369, 5 }, { 57370, 6 }, { 57371, 7 }, { 57372, 8 }, { 57373, 9 }, { 57374, 10 },
        { 57375, 11 }, { 57376, 12 }, { 57377, 13 }, { 57378, 14 }, { 57379, 15 }, { 57380, 16 },
        { 57381, 17 }, { 57382, 18 }, { 57383, 19 }, { 57384, 20 }, { 57385, 21 }, { 57386, 22 },
    });
    atexit(sub_000000014152AA20);
}
