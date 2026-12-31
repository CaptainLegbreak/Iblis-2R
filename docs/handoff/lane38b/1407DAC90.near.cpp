// iblis: std:c++17
#include <new>
#include <string.h>
// A string with its own storage.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141311330() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_141311330(const Text_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_141311330()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};

unsigned long long sub_000000014005F960(const void* pKey, unsigned long long nKeyLength);   // 0x000000014005F960
struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pMap, unsigned long long nRequested);   // 0x0000000140077F70
bool sub_0000000140077410(Set_140077F70* pHash);   // 0x0000000140077410
struct IAllocator { virtual void Slot0(); virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment); };
// What a name stands for: an object that is counted by its owners.
struct Shared_1407DAC90
{
    void* pObject;                          // 0x00
    void* pCounts;                          // 0x08

    __forceinline Shared_1407DAC90(Shared_1407DAC90&& t) : pObject(t.pObject), pCounts(t.pCounts)
    {
        t.pObject = nullptr;
        t.pCounts = nullptr;
    }
};
struct Pair_1407DAC90
{
    Text_141311330 tKey;                    // 0x00
    Shared_1407DAC90 tValue;                // 0x28

    __forceinline Pair_1407DAC90(const StringView& t, Shared_1407DAC90&& tShared) : tKey(t.pData, t.nSize), tValue(static_cast<Shared_1407DAC90&&>(tShared)) {}
    ~Pair_1407DAC90();
};
void sub_00000001407DAC10(Pair_1407DAC90* pPair);   // 0x00000001407DAC10
struct Node_1407DAC90
{
    Node_1407DAC90* pNext;                            // 0x00
    Pair_1407DAC90 tPair;                             // 0x08

    __forceinline Node_1407DAC90(const StringView& tKey, Shared_1407DAC90&& tValue) : pNext(nullptr), tPair(tKey, static_cast<Shared_1407DAC90&&>(tValue)) {}
};
struct Iterator
{
    Node_1407DAC90* pNode;                            // 0x00
    Node_1407DAC90** ppBucket;                        // 0x08
    Node_1407DAC90** ppEnd;                           // 0x10

    __forceinline Iterator(Node_1407DAC90* p, Node_1407DAC90** pp, Node_1407DAC90** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
};
struct Inserted
{
    Iterator tWhere;                        // 0x00
    bool bNew;                              // 0x18

    __forceinline Inserted(const Iterator& t, const bool& b) : tWhere(t), bNew(b) {}
};
__forceinline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    const unsigned long long nCompare = nRight >= nLeft ? nLeft : nRight;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)(nLeft - nRight);
}
template <class T> struct Held { T v; };
__forceinline Node_1407DAC90** FindLink(Node_1407DAC90** ppLink, Node_1407DAC90* pNode, const char* pData, unsigned long long nSize)
{
    while (pNode)
    {
        if (CompareText(pData, nSize, pNode->tPair.tKey.pData, pNode->tPair.tKey.nSize) == 0)
            break;
        ppLink = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppLink;
}
__forceinline Node_1407DAC90** FindLinkS(Node_1407DAC90** ppLink, Node_1407DAC90* pNode, const StringView& t) { return FindLink(ppLink, pNode, t.pData, t.nSize); }
__forceinline unsigned long long HashOf(const Text_141311330& t) { return sub_000000014005F960(t.pData, t.nSize); }
struct Texts_1407DAC90
{
    unsigned long long nBuckets;            // 0x00
    Node_1407DAC90** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    __forceinline bool Grow()
    {
        if (static_cast<float>(nSize) / static_cast<float>(nBuckets) > fMaxLoadFactor)
        {
            sub_0000000140077F70((Set_140077F70*)this, nBuckets * 2);
            return true;
        }
        return false;
    }
    __forceinline Node_1407DAC90** End() { Node_1407DAC90** const pp = ppBuckets; return pp + nBuckets; }
    __forceinline Node_1407DAC90** BucketOf(unsigned long long nHash) const { return &ppBuckets[nHash & (nBuckets - 1)]; }
    Inserted Emplace(const StringView& tKey, Shared_1407DAC90&& tValue);
};
struct Memory;
struct MemoryTable { void* p00; void* (*pfnAllocate)(Memory* pMemory, unsigned long long nSize, unsigned long long nAlignment); };
struct Memory { const MemoryTable* pTable; };
inline void* Allocate(unsigned long long nSize, unsigned long long nAlign)
{
    Memory* const p = (Memory*)sub_0000000140B3AC60();
    void* (*pfnAllocate)(Memory*, unsigned long long, unsigned long long) = p->pTable->pfnAllocate;
    return pfnAllocate(p, nSize, nAlign);
}

// Adds a text under a name, unless there is one already: then the new one is thrown away again. The result says where the
// text is, and whether it is new.
// 0x00000001407DAC90
Inserted Texts_1407DAC90::Emplace(const StringView& tKey, Shared_1407DAC90&& tValue)
{
    if (!ppBuckets)
        sub_0000000140077F70((Set_140077F70*)this, nBuckets);
    Node_1407DAC90* const pNew = new (Allocate(sizeof(Node_1407DAC90), 16)) Node_1407DAC90(tKey, static_cast<Shared_1407DAC90&&>(tValue));
    Pair_1407DAC90& tPair = pNew->tPair;
    StringView tText;
    tText.nSize = tPair.tKey.nSize;
    tText.pData = tPair.tKey.pData;
    const unsigned long long& nLength = tText.nSize;
    const char* const& pText = tText.pData;
    unsigned long long nBucket = sub_000000014005F960(pText, nLength);
    nBucket &= nBuckets - 1;
    Node_1407DAC90* const pFirst = ppBuckets[nBucket];
    Node_1407DAC90** ppBucket = &ppBuckets[nBucket];
    Node_1407DAC90** const ppLink = FindLink(ppBucket, pFirst, pText, nLength);
    if (Node_1407DAC90* const pOld = *ppLink)
    {
        sub_00000001407DAC10(&tPair);
        sub_0000000140B3AC60()->Free(pNew);
        return Inserted(Iterator(pOld, ppBucket, ppBuckets + nBuckets), false);
    }
    pNew->pNext = nullptr;
    *ppLink = pNew;
    ++nSize;
    const bool bMoved = Grow();
    const unsigned long long nCount = nBuckets;
    Node_1407DAC90** const ppFirst = ppBuckets;
    if (bMoved)
        ppBucket = &ppFirst[HashOf(tPair.tKey) & (nCount - 1)];
    return Inserted(Iterator(pNew, ppBucket, ppFirst + nCount), true);
}
