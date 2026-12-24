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
struct Color_140038A60
{
    int nRed;                               // 0x00
    int nGreen;                             // 0x04
    int nBlue;                              // 0x08
    int nAlpha;                             // 0x0C
};
struct TypedColor_140038A60
{
    int nType;                              // 0x00
    Color_140038A60 tColor;                 // 0x04
};
struct ColorPair_140038A60
{
    int nKey;                               // 0x00
    TypedColor_140038A60 tValue;            // 0x04

    ColorPair_140038A60(int nNewKey, const TypedColor_140038A60& tNew) : nKey(nNewKey), tValue(tNew) {}
};
struct Node_140038A60
{
    Node_140038A60* pNext;                  // 0x00
    ColorPair_140038A60 tPair;                // 0x08
};
struct BlzIntHashTable
{
    unsigned long long nBucketCount;        // 0x00
    Node_140038A60** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
extern const Color_140038A60 g_0000000141577470;   // 0x0000000141577470
extern const Color_140038A60 g_0000000141577490;   // 0x0000000141577490
extern const Color_140038A60 g_0000000141577480;   // 0x0000000141577480
extern const Color_140038A60 g_00000001415774A0;   // 0x00000001415774A0
extern const Color_140038A60 g_00000001415774B0;   // 0x00000001415774B0
extern const Color_140038A60 g_00000001415774C0;   // 0x00000001415774C0
extern const Color_140038A60 g_00000001415774D0;   // 0x00000001415774D0
extern const Color_140038A60 g_00000001415774E0;   // 0x00000001415774E0
extern const Color_140038A60 g_00000001415774F0;   // 0x00000001415774F0
extern unsigned long long g_0000000141999568;   // 0x0000000141999568
// The map starts at that count.
inline BlzIntHashTable& Map() { return *reinterpret_cast<BlzIntHashTable*>(&g_0000000141999568); }
void sub_00000001405F2310(BlzIntHashTable* pUnused, unsigned long long nRequested);   // 0x00000001405F2310
void sub_0000000141528400();   // 0x0000000141528400
bool sub_00000001405F2220();   // 0x00000001405F2220
extern "C" int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC

inline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
inline Node_140038A60** FindLink(Node_140038A60** ppLink, const int& nKey)
{
    for (Node_140038A60* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->tPair.nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}
// Adds a pair unless its key is there. The table grows when it gets too full.
inline void Insert(const ColorPair_140038A60& tPair)
{
    const unsigned long long nHash = HashKey(tPair.nKey);
    if (!Map().ppBuckets)
        sub_00000001405F2310(nullptr, Map().nBucketCount);
    Node_140038A60** ppLink = FindLink(&Map().ppBuckets[nHash & (Map().nBucketCount - 1)], tPair.nKey);
    if (*ppLink)
        return;
    Node_140038A60* pNode = (Node_140038A60*)Allocate16(sizeof(Node_140038A60));
    pNode->pNext = nullptr;
    pNode->tPair = tPair;
    *ppLink = pNode;
    ++Map().nSize;
    sub_00000001405F2220();
}

inline void InsertAll(std::initializer_list<ColorPair_140038A60> tPairs)
{
    for (const ColorPair_140038A60& tPair : tPairs)
        Insert(tPair);
}

// Fills a global map from a list of pairs at start-up (the compiler's dynamic initializer of the map).
// 0x0000000140038A60
void sub_0000000140038A60()
{
    InsertAll({
        { 30, { 0, g_00000001415774A0 } },
        { 31, { 2, g_00000001415774C0 } },
        { 32, { 2, g_0000000141577480 } },
        { 33, { 0, g_00000001415774B0 } },
        { 34, { 2, g_0000000141577490 } },
        { 35, { 9, g_0000000141577470 } },
        { 36, { 1, g_00000001415774F0 } },
        { 37, { 0, g_00000001415774D0 } },
        { 38, { 1, g_00000001415774E0 } } });
    atexit(sub_0000000141528400);
}
