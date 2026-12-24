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
struct Color_140038E60
{
    int nRed;                               // 0x00
    int nGreen;                             // 0x04
    int nBlue;                              // 0x08
    int nAlpha;                             // 0x0C
};
struct TypedColor_140038E60
{
    int nType;                              // 0x00
    Color_140038E60 tColor;                 // 0x04
};
struct ColorPair_140038E60
{
    int nKey;                               // 0x00
    TypedColor_140038E60 tValue;            // 0x04

    ColorPair_140038E60(int nNewKey, const TypedColor_140038E60& tNew) : nKey(nNewKey), tValue(tNew) {}
};
struct Node_140038E60
{
    Node_140038E60* pNext;                  // 0x00
    ColorPair_140038E60 tPair;                // 0x08
};
struct BlzIntHashTable
{
    unsigned long long nBucketCount;        // 0x00
    Node_140038E60** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
extern const Color_140038E60 g_0000000141A88518;   // 0x0000000141A88518
extern const Color_140038E60 g_0000000141A88528;   // 0x0000000141A88528
extern const Color_140038E60 g_0000000141A88538;   // 0x0000000141A88538
extern const Color_140038E60 g_0000000141A88548;   // 0x0000000141A88548
extern const Color_140038E60 g_0000000141A88558;   // 0x0000000141A88558
extern const Color_140038E60 g_0000000141A88568;   // 0x0000000141A88568
extern const Color_140038E60 g_0000000141A88578;   // 0x0000000141A88578
extern const Color_140038E60 g_0000000141A88588;   // 0x0000000141A88588
extern const Color_140038E60 g_0000000141A88598;   // 0x0000000141A88598
extern const Color_140038E60 g_0000000141A885A8;   // 0x0000000141A885A8
extern const Color_140038E60 g_0000000141A885B8;   // 0x0000000141A885B8
extern const Color_140038E60 g_0000000141A885C8;   // 0x0000000141A885C8
extern const Color_140038E60 g_0000000141A885D8;   // 0x0000000141A885D8
extern const Color_140038E60 g_0000000141A885E8;   // 0x0000000141A885E8
extern const Color_140038E60 g_0000000141A885F8;   // 0x0000000141A885F8
extern const Color_140038E60 g_0000000141A88608;   // 0x0000000141A88608
extern const Color_140038E60 g_0000000141A88618;   // 0x0000000141A88618
extern unsigned long long g_0000000141A888A0;   // 0x0000000141A888A0
// The map starts at that count.
inline BlzIntHashTable& Map() { return *reinterpret_cast<BlzIntHashTable*>(&g_0000000141A888A0); }
void sub_000000014067B0A0(BlzIntHashTable* pUnused, unsigned long long nRequested);   // 0x000000014067B0A0
void sub_00000001415B7030();   // 0x00000001415B7030
bool sub_000000014067AE00();   // 0x000000014067AE00
extern "C" int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C

inline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
inline Node_140038E60** FindLink(Node_140038E60** ppLink, const int& nKey)
{
    for (Node_140038E60* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->tPair.nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}
// Adds a pair unless its key is there. The table grows when it gets too full.
inline void Insert(const ColorPair_140038E60& tPair)
{
    const unsigned long long nHash = HashKey(tPair.nKey);
    if (!Map().ppBuckets)
        sub_000000014067B0A0(nullptr, Map().nBucketCount);
    Node_140038E60** ppLink = FindLink(&Map().ppBuckets[nHash & (Map().nBucketCount - 1)], tPair.nKey);
    if (*ppLink)
        return;
    Node_140038E60* pNode = (Node_140038E60*)Allocate16(sizeof(Node_140038E60));
    pNode->pNext = nullptr;
    pNode->tPair = tPair;
    *ppLink = pNode;
    ++Map().nSize;
    sub_000000014067AE00();
}

inline void InsertAll(std::initializer_list<ColorPair_140038E60> tPairs)
{
    for (const ColorPair_140038E60& tPair : tPairs)
        Insert(tPair);
}

// Fills a global map from a list of pairs at start-up (the compiler's dynamic initializer of the map).
// 0x0000000140038E60
void sub_0000000140038E60()
{
    InsertAll({
        { 13, { 0, g_0000000141A88518 } },
        { 14, { 4, g_0000000141A88528 } },
        { 15, { 9, g_0000000141A88538 } },
        { 16, { 8, g_0000000141A88548 } },
        { 17, { 10, g_0000000141A88558 } },
        { 18, { 3, g_0000000141A88568 } },
        { 19, { 2, g_0000000141A88578 } },
        { 20, { 4, g_0000000141A88588 } },
        { 21, { 0, g_0000000141A88598 } },
        { 22, { 0, g_0000000141A885A8 } },
        { 23, { 0, g_0000000141A885B8 } },
        { 24, { 0, g_0000000141A885C8 } },
        { 25, { 5, g_0000000141A885E8 } },
        { 26, { 8, g_0000000141A885F8 } },
        { 27, { 5, g_0000000141A885D8 } },
        { 28, { 8, g_0000000141A88608 } },
        { 29, { 11, g_0000000141A88618 } } });
    atexit(sub_00000001415B7030);
}
