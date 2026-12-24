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
struct Color_140038B10
{
    int nRed;                               // 0x00
    int nGreen;                             // 0x04
    int nBlue;                              // 0x08
    int nAlpha;                             // 0x0C
};
struct TypedColor_140038B10
{
    int nType;                              // 0x00
    Color_140038B10 tColor;                 // 0x04
};
struct ColorPair_140038B10
{
    int nKey;                               // 0x00
    TypedColor_140038B10 tValue;            // 0x04

    ColorPair_140038B10(int nNewKey, const TypedColor_140038B10& tNew) : nKey(nNewKey), tValue(tNew) {}
};
struct Node_140038B10
{
    Node_140038B10* pNext;                  // 0x00
    ColorPair_140038B10 tPair;                // 0x08
};
struct BlzIntHashTable
{
    unsigned long long nBucketCount;        // 0x00
    Node_140038B10** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
extern const Color_140038B10 g_0000000141659210;   // 0x0000000141659210
extern const Color_140038B10 g_0000000141659220;   // 0x0000000141659220
extern const Color_140038B10 g_0000000141659230;   // 0x0000000141659230
extern const Color_140038B10 g_0000000141659240;   // 0x0000000141659240
extern const Color_140038B10 g_0000000141659250;   // 0x0000000141659250
extern const Color_140038B10 g_0000000141659260;   // 0x0000000141659260
extern const Color_140038B10 g_0000000141659270;   // 0x0000000141659270
extern const Color_140038B10 g_0000000141659280;   // 0x0000000141659280
extern const Color_140038B10 g_0000000141659290;   // 0x0000000141659290
extern unsigned long long g_0000000141A88740;   // 0x0000000141A88740
// The map starts at that count.
inline BlzIntHashTable& Map() { return *reinterpret_cast<BlzIntHashTable*>(&g_0000000141A88740); }
void sub_0000000140661C50(BlzIntHashTable* pUnused, unsigned long long nRequested);   // 0x0000000140661C50
void sub_00000001415B6B80();   // 0x00000001415B6B80
bool sub_0000000140661B60();   // 0x0000000140661B60
extern "C" int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C

inline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
inline Node_140038B10** FindLink(Node_140038B10** ppLink, const int& nKey)
{
    for (Node_140038B10* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->tPair.nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}
// Adds a pair unless its key is there. The table grows when it gets too full.
inline void Insert(const ColorPair_140038B10& tPair)
{
    const unsigned long long nHash = HashKey(tPair.nKey);
    if (!Map().ppBuckets)
        sub_0000000140661C50(nullptr, Map().nBucketCount);
    Node_140038B10** ppLink = FindLink(&Map().ppBuckets[nHash & (Map().nBucketCount - 1)], tPair.nKey);
    if (*ppLink)
        return;
    Node_140038B10* pNode = (Node_140038B10*)Allocate16(sizeof(Node_140038B10));
    pNode->pNext = nullptr;
    pNode->tPair = tPair;
    *ppLink = pNode;
    ++Map().nSize;
    sub_0000000140661B60();
}

inline void InsertAll(std::initializer_list<ColorPair_140038B10> tPairs)
{
    for (const ColorPair_140038B10& tPair : tPairs)
        Insert(tPair);
}

// Fills a global map from a list of pairs at start-up (the compiler's dynamic initializer of the map).
// 0x0000000140038B10
void sub_0000000140038B10()
{
    InsertAll({
        { 30, { 0, g_0000000141659240 } },
        { 31, { 2, g_0000000141659260 } },
        { 32, { 2, g_0000000141659230 } },
        { 33, { 0, g_0000000141659250 } },
        { 34, { 2, g_0000000141659220 } },
        { 35, { 9, g_0000000141659210 } },
        { 36, { 1, g_0000000141659290 } },
        { 37, { 0, g_0000000141659270 } },
        { 38, { 1, g_0000000141659280 } } });
    atexit(sub_00000001415B6B80);
}
