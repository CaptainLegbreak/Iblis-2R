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
// A text and its length.
struct TextView_140039790
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
    constexpr TextView_140039790(const char* pNewText) : pText(pNewText), nLength(__builtin_strlen(pNewText)) {}
    constexpr TextView_140039790(const TextView_140039790& tOther) : pText(tOther.pText), nLength(tOther.nLength) {}
};
struct ViewPair_140039790
{
    int nKey;                               // 0x00
    TextView_140039790 tText;               // 0x08
};
struct Node_140039790
{
    Node_140039790* pNext;                  // 0x00
    ViewPair_140039790 tPair;                // 0x08
};
struct BlzIntHashTable
{
    unsigned long long nBucketCount;        // 0x00
    Node_140039790** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
extern BlzIntHashTable g_0000000141999E90;   // 0x0000000141999E90
void sub_0000000140666CE0(BlzIntHashTable* pUnused, unsigned long long nRequested);   // 0x0000000140666CE0
void sub_000000014152AA10();   // 0x000000014152AA10
extern "C" int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC

inline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
inline Node_140039790** FindLink(Node_140039790** ppLink, const int& nKey)
{
    for (Node_140039790* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->tPair.nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}
// Adds a pair unless its key is there. The table grows when it gets too full.
inline void Insert(const ViewPair_140039790& tPair)
{
    const unsigned long long nHash = HashKey(tPair.nKey);
    if (!g_0000000141999E90.ppBuckets)
        sub_0000000140666CE0(nullptr, g_0000000141999E90.nBucketCount);
    Node_140039790** ppLink = FindLink(&g_0000000141999E90.ppBuckets[nHash & (g_0000000141999E90.nBucketCount - 1)], tPair.nKey);
    if (*ppLink)
        return;
    Node_140039790* pNode = (Node_140039790*)Allocate16(sizeof(Node_140039790));
    pNode->pNext = nullptr;
    pNode->tPair.nKey = tPair.nKey;
    pNode->tPair.tText.pText = tPair.tText.pText;
    pNode->tPair.tText.nLength = tPair.tText.nLength;
    *ppLink = pNode;
    ++g_0000000141999E90.nSize;
    if ((float)g_0000000141999E90.nSize / (float)g_0000000141999E90.nBucketCount > g_0000000141999E90.fMaxLoadFactor)
        sub_0000000140666CE0(nullptr, g_0000000141999E90.nBucketCount * 2);
}

inline void InsertAll(std::initializer_list<ViewPair_140039790> tPairs)
{
    for (const ViewPair_140039790& tPair : tPairs)
        Insert(tPair);
}

// Fills a global map from a list of pairs at start-up (the compiler's dynamic initializer of the map).
// 0x0000000140039790
void sub_0000000140039790()
{
    InsertAll({
        { 0xE000, "Dpad" },
        { 0xE001, "DpadUp" },
        { 0xE002, "DpadDown" },
        { 0xE003, "DpadLeft" },
        { 0xE004, "DpadRight" },
        { 0xE005, "ButtonStart" },
        { 0xE006, "ButtonSelect" },
        { 0xE007, "StickLeft" },
        { 0xE008, "StickLeftButton" },
        { 0xE009, "StickRight" },
        { 0xE00A, "StickRightButton" },
        { 0xE00B, "BumperLeft" },
        { 0xE00C, "BumperRight" },
        { 0xE00D, "TriggerLeft" },
        { 0xE00E, "TriggerRight" },
        { 0xE00F, "ButtonBottom" },
        { 0xE010, "ButtonRight" },
        { 0xE011, "ButtonLeft" },
        { 0xE012, "ButtonTop" } });
    atexit(sub_000000014152AA10);
}
