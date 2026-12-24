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
struct TextPair_140039E00
{
    int nKey;                               // 0x00
    const char* szValue;                    // 0x08
};
struct Node_140039E00
{
    Node_140039E00* pNext;                  // 0x00
    TextPair_140039E00 tPair;                // 0x08
};
struct BlzIntHashTable
{
    unsigned long long nBucketCount;        // 0x00
    Node_140039E00** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
extern BlzIntHashTable g_0000000141999F10;   // 0x0000000141999F10
// iblis: differs the same map, seen with its pair type and its load factor
void sub_0000000140666900(BlzIntHashTable* pUnused, unsigned long long nRequested);   // 0x0000000140666900
void sub_000000014152AA30();   // 0x000000014152AA30
extern "C" int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC

inline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
inline Node_140039E00** FindLink(Node_140039E00** ppLink, const int& nKey)
{
    for (Node_140039E00* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->tPair.nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}
// Adds a pair unless its key is there. The table grows when it gets too full.
inline void Insert(const TextPair_140039E00& tPair)
{
    const unsigned long long nHash = HashKey(tPair.nKey);
    if (!g_0000000141999F10.ppBuckets)
        sub_0000000140666900(nullptr, g_0000000141999F10.nBucketCount);
    Node_140039E00** ppLink = FindLink(&g_0000000141999F10.ppBuckets[nHash & (g_0000000141999F10.nBucketCount - 1)], tPair.nKey);
    if (*ppLink)
        return;
    Node_140039E00* pNode = (Node_140039E00*)Allocate16(sizeof(Node_140039E00));
    pNode->pNext = nullptr;
    pNode->tPair = tPair;
    *ppLink = pNode;
    ++g_0000000141999F10.nSize;
    if ((float)g_0000000141999F10.nSize / (float)g_0000000141999F10.nBucketCount > g_0000000141999F10.fMaxLoadFactor)
        sub_0000000140666900(nullptr, g_0000000141999F10.nBucketCount * 2);
}

inline void InsertAll(std::initializer_list<TextPair_140039E00> tPairs)
{
    for (const TextPair_140039E00& tPair : tPairs)
        Insert(tPair);
}

// Fills a global map from a list of pairs at start-up (the compiler's dynamic initializer of the map).
// 0x0000000140039E00
void sub_0000000140039E00()
{
    InsertAll({
        { 0xE031, "Controller/HUD/EffectIcons/Immune_Fire" },
        { 0xE032, "Controller/HUD/EffectIcons/Immune_Ice" },
        { 0xE033, "Controller/HUD/EffectIcons/Immune_Lightning" },
        { 0xE034, "Controller/HUD/EffectIcons/Immune_Poison" },
        { 0xE035, "Controller/HUD/EffectIcons/Immune_Physical" },
        { 0xE036, "Controller/HUD/EffectIcons/Immune_Magic" },
        { 0xE037, "Controller/HUD/EffectIcons/Icon_Desecrated" },
    });
    atexit(sub_000000014152AA30);
}
