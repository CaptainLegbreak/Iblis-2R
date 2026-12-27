#include <initializer_list>
#include <new>
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
#pragma function(memcmp)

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
struct TextView_14003BEF0
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
    constexpr TextView_14003BEF0(const char* pNewText) : pText(pNewText), nLength(__builtin_strlen(pNewText)) {}
    constexpr TextView_14003BEF0(const TextView_14003BEF0& tOther) : pText(tOther.pText), nLength(tOther.nLength) {}
};
// The name of a part of the body and its number.
struct Pair_14003BEF0
{
    TextView_14003BEF0 tName;               // 0x00
    unsigned char nPart;                    // 0x10
    constexpr Pair_14003BEF0(const char* pNewName, unsigned char nNewPart) : tName(pNewName), nPart(nNewPart) {}
    constexpr Pair_14003BEF0(const Pair_14003BEF0& tOther) : tName(tOther.tName), nPart(tOther.nPart) {}
};
struct BlzHashNode
{
    BlzHashNode* pNext;                     // 0x00
    Pair_14003BEF0 tPair;                   // 0x08
};
struct BlzHashTable
{
    unsigned long long nBucketCount;        // 0x00
    BlzHashNode** ppBuckets;                // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
extern BlzHashTable g_0000000141AD0BD0;   // 0x0000000141AD0BD0
unsigned long long sub_000000014005F960(const void* pKey, unsigned long long nKeyLength);   // 0x000000014005F960
void sub_00000001406991A0(BlzHashTable* pUnused, unsigned long long nRequested);   // 0x00000001406991A0
void sub_000000014152B010();   // 0x000000014152B010
extern "C" int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC

inline int Compare(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    const unsigned long long nCommon = nRight < nLeft ? nRight : nLeft;
    if (nCommon)
    {
        const int nResult = memcmp(pLeft, pRight, nCommon);
        if (nResult)
            return nResult;
    }
    return (int)nLeft - (int)nRight;
}
inline BlzHashNode** FindLink(BlzHashNode** ppLink, const TextView_14003BEF0& tName)
{
    BlzHashNode* pNode = *ppLink;
    if (pNode)
    {
        const char* pText = tName.pText;
        const unsigned long long nLength = tName.nLength;
        do
        {
            if (Compare(pText, nLength, pNode->tPair.tName.pText, pNode->tPair.tName.nLength) == 0)
                break;
            ppLink = &pNode->pNext;
            pNode = *ppLink;
        } while (pNode);
    }
    return ppLink;
}
// Adds a pair unless its name is there. The table grows when it gets too full.
inline void Insert(const Pair_14003BEF0& tPair)
{
    const unsigned long long nHash = sub_000000014005F960(tPair.tName.pText, tPair.tName.nLength);
    if (!g_0000000141AD0BD0.ppBuckets)
        sub_00000001406991A0(nullptr, g_0000000141AD0BD0.nBucketCount);
    BlzHashNode** ppLink = FindLink(&g_0000000141AD0BD0.ppBuckets[nHash & (g_0000000141AD0BD0.nBucketCount - 1)], tPair.tName);
    if (*ppLink)
        return;
    BlzHashNode* pNode = (BlzHashNode*)Allocate16(sizeof(BlzHashNode));
    pNode->pNext = nullptr;
    new (&pNode->tPair) Pair_14003BEF0(tPair);
    *ppLink = pNode;
    ++g_0000000141AD0BD0.nSize;
    if ((float)g_0000000141AD0BD0.nSize / (float)g_0000000141AD0BD0.nBucketCount > g_0000000141AD0BD0.fMaxLoadFactor)
        sub_00000001406991A0(nullptr, g_0000000141AD0BD0.nBucketCount * 2);
}

inline void InsertAll(std::initializer_list<Pair_14003BEF0> tPairs)
{
    for (const Pair_14003BEF0& tPair : tPairs)
        Insert(tPair);
}

// Fills a global map from the names of the parts of a body to their numbers at start-up (the compiler's dynamic
// initializer of the map).
// 0x000000014003BEF0
void sub_000000014003BEF0()
{
    InsertAll({
        { "head", 0 }, { "torso", 1 }, { "legs", 2 }, { "rarm", 3 }, { "larm", 4 }, { "rhand", 5 }, { "lhand", 6 },
        { "shield", 7 }, { "special1", 8 }, { "special2", 9 }, { "special3", 10 }, { "special4", 11 }, { "special5", 12 },
        { "special6", 13 }, { "special7", 14 }, { "special8", 15 } });
    atexit(sub_000000014152B010);
}
