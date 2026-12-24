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
struct Color_140038DB0
{
    int nRed;                               // 0x00
    int nGreen;                             // 0x04
    int nBlue;                              // 0x08
    int nAlpha;                             // 0x0C
};
struct TypedColor_140038DB0
{
    int nType;                              // 0x00
    Color_140038DB0 tColor;                 // 0x04
};
struct ColorPair_140038DB0
{
    int nKey;                               // 0x00
    TypedColor_140038DB0 tValue;            // 0x04

    ColorPair_140038DB0(int nNewKey, const TypedColor_140038DB0& tNew) : nKey(nNewKey), tValue(tNew) {}
};
struct Node_140038DB0
{
    Node_140038DB0* pNext;                  // 0x00
    ColorPair_140038DB0 tPair;                // 0x08
};
struct BlzIntHashTable
{
    unsigned long long nBucketCount;        // 0x00
    Node_140038DB0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
extern const Color_140038DB0 g_0000000141999318;   // 0x0000000141999318
extern const Color_140038DB0 g_0000000141999328;   // 0x0000000141999328
extern const Color_140038DB0 g_0000000141999338;   // 0x0000000141999338
extern const Color_140038DB0 g_0000000141999348;   // 0x0000000141999348
extern const Color_140038DB0 g_0000000141999358;   // 0x0000000141999358
extern const Color_140038DB0 g_0000000141999368;   // 0x0000000141999368
extern const Color_140038DB0 g_0000000141999378;   // 0x0000000141999378
extern const Color_140038DB0 g_0000000141999388;   // 0x0000000141999388
extern const Color_140038DB0 g_0000000141999398;   // 0x0000000141999398
extern const Color_140038DB0 g_00000001419993A8;   // 0x00000001419993A8
extern const Color_140038DB0 g_00000001419993B8;   // 0x00000001419993B8
extern const Color_140038DB0 g_00000001419993C8;   // 0x00000001419993C8
extern const Color_140038DB0 g_00000001419993D8;   // 0x00000001419993D8
extern const Color_140038DB0 g_00000001419993E8;   // 0x00000001419993E8
extern const Color_140038DB0 g_00000001419993F8;   // 0x00000001419993F8
extern const Color_140038DB0 g_0000000141999408;   // 0x0000000141999408
extern const Color_140038DB0 g_0000000141999418;   // 0x0000000141999418
extern unsigned long long g_00000001419996C8;   // 0x00000001419996C8
// The map starts at that count.
inline BlzIntHashTable& Map() { return *reinterpret_cast<BlzIntHashTable*>(&g_00000001419996C8); }
void sub_000000014060B700(BlzIntHashTable* pUnused, unsigned long long nRequested);   // 0x000000014060B700
void sub_00000001415288B0();   // 0x00000001415288B0
bool sub_000000014060B460();   // 0x000000014060B460
extern "C" int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC

inline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
inline Node_140038DB0** FindLink(Node_140038DB0** ppLink, const int& nKey)
{
    for (Node_140038DB0* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->tPair.nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}
// Adds a pair unless its key is there. The table grows when it gets too full.
inline void Insert(const ColorPair_140038DB0& tPair)
{
    const unsigned long long nHash = HashKey(tPair.nKey);
    if (!Map().ppBuckets)
        sub_000000014060B700(nullptr, Map().nBucketCount);
    Node_140038DB0** ppLink = FindLink(&Map().ppBuckets[nHash & (Map().nBucketCount - 1)], tPair.nKey);
    if (*ppLink)
        return;
    Node_140038DB0* pNode = (Node_140038DB0*)Allocate16(sizeof(Node_140038DB0));
    pNode->pNext = nullptr;
    pNode->tPair = tPair;
    *ppLink = pNode;
    ++Map().nSize;
    sub_000000014060B460();
}

inline void InsertAll(std::initializer_list<ColorPair_140038DB0> tPairs)
{
    for (const ColorPair_140038DB0& tPair : tPairs)
        Insert(tPair);
}

// Fills a global map from a list of pairs at start-up (the compiler's dynamic initializer of the map).
// 0x0000000140038DB0
void sub_0000000140038DB0()
{
    InsertAll({
        { 13, { 0, g_0000000141999318 } },
        { 14, { 4, g_0000000141999328 } },
        { 15, { 9, g_0000000141999338 } },
        { 16, { 8, g_0000000141999348 } },
        { 17, { 10, g_0000000141999358 } },
        { 18, { 3, g_0000000141999368 } },
        { 19, { 2, g_0000000141999378 } },
        { 20, { 4, g_0000000141999388 } },
        { 21, { 0, g_0000000141999398 } },
        { 22, { 0, g_00000001419993A8 } },
        { 23, { 0, g_00000001419993B8 } },
        { 24, { 0, g_00000001419993C8 } },
        { 25, { 5, g_00000001419993E8 } },
        { 26, { 8, g_00000001419993F8 } },
        { 27, { 5, g_00000001419993D8 } },
        { 28, { 8, g_0000000141999408 } },
        { 29, { 11, g_0000000141999418 } } });
    atexit(sub_00000001415288B0);
}
