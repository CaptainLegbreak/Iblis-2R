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
// Two numbers that are hashed and compared as one.
struct Key_140046900
{
    unsigned long long nWord;

    Key_140046900(unsigned int nFirst, unsigned int nSecond) : nWord(nFirst | (unsigned long long)nSecond << 32) {}
};
struct Pair_140046900
{
    Key_140046900 tKey;                     // 0x00
    int nValue;                             // 0x08
};
struct Node_140046900
{
    Node_140046900* pNext;                  // 0x00
    Pair_140046900 tPair;                // 0x08
};
struct BlzHashTable
{
    unsigned long long nBucketCount;        // 0x00
    Node_140046900** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
extern BlzHashTable g_0000000141D1CBE8;   // 0x0000000141D1CBE8
void sub_0000000140C03910(BlzHashTable* pUnused, unsigned long long nRequested);   // 0x0000000140C03910
void sub_00000001415BF150();   // 0x00000001415BF150
extern "C" int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C

inline unsigned long long HashKey(const unsigned long long& nKey)
{
    unsigned long long h = (nKey ^ (nKey >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
inline Node_140046900** FindLink(Node_140046900** ppLink, const unsigned long long& nKey)
{
    for (Node_140046900* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->tPair.tKey.nWord)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}
// Adds a pair unless its key is there. The table grows when it gets too full.
inline void Insert(const Pair_140046900& tPair)
{
    const unsigned long long nHash = HashKey(tPair.tKey.nWord);
    if (!g_0000000141D1CBE8.ppBuckets)
        sub_0000000140C03910(nullptr, g_0000000141D1CBE8.nBucketCount);
    Node_140046900** ppLink = FindLink(&g_0000000141D1CBE8.ppBuckets[nHash & (g_0000000141D1CBE8.nBucketCount - 1)], tPair.tKey.nWord);
    if (*ppLink)
        return;
    Node_140046900* pNode = (Node_140046900*)Allocate16(sizeof(Node_140046900));
    pNode->pNext = nullptr;
    pNode->tPair = tPair;
    *ppLink = pNode;
    ++g_0000000141D1CBE8.nSize;
    if ((float)g_0000000141D1CBE8.nSize / (float)g_0000000141D1CBE8.nBucketCount > g_0000000141D1CBE8.fMaxLoadFactor)
        sub_0000000140C03910(nullptr, g_0000000141D1CBE8.nBucketCount * 2);
}

inline void InsertAll(std::initializer_list<Pair_140046900> tPairs)
{
    for (const Pair_140046900& tPair : tPairs)
        Insert(tPair);
}

// Fills a global map from a list of pairs at start-up (the compiler's dynamic initializer of the map).
// 0x0000000140046900
void sub_0000000140046900()
{
    InsertAll({ { { 33, 3 }, 0 }, { { 9, 5 }, 1 }, { { 1, 4 }, 2 }, { { 13, 3 }, 3 } });
    atexit(sub_00000001415BF150);
}
