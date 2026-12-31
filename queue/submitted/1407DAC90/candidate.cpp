// iblis: std:c++17
#include <new>
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
#pragma function(memcmp)
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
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
struct Owner_1407DAC10;
void sub_00000001407DAC10(Owner_1407DAC10* pPair);   // 0x00000001407DAC10

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141311330(const StringView& t) { sub_000000014005CDB0((String_1400357E0*)this, t.pData, t.nSize); }
    __forceinline ~Text_141311330()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};
__declspec(noalias) unsigned long long sub_000000014005F960(unsigned long long pKey, unsigned long long nKeyLength);   // 0x000000014005F960
// iblis: differs the original was built knowing that this hash writes nothing but its own locals; noalias says the same, and only when the key isn't a pointer
struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pMap, unsigned long long nRequested);   // 0x0000000140077F70
struct Pair_1407DAC90
{
    Text_141311330 tKey;                    // 0x00
    Shared_1407DAC90 tValue;               // 0x28

    __forceinline Pair_1407DAC90(const StringView& tName, Shared_1407DAC90&& tShared) : tKey(tName), tValue((Shared_1407DAC90&&)tShared) {}
    __forceinline ~Pair_1407DAC90() {}
};
struct Node_1407DAC90
{
    Node_1407DAC90* pNext;                  // 0x00
    Pair_1407DAC90 tPair;                   // 0x08
};
struct Iterator_1407DAC90
{
    Node_1407DAC90* pNode;                  // 0x00
    Node_1407DAC90** ppBucket;              // 0x08
    Node_1407DAC90** ppEnd;                 // 0x10

    __forceinline Iterator_1407DAC90(Node_1407DAC90* p, Node_1407DAC90** pp, Node_1407DAC90** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
};
struct Inserted_1407DAC90
{
    Iterator_1407DAC90 tWhere;              // 0x00
    bool bNew;                              // 0x18

    __forceinline Inserted_1407DAC90(const Iterator_1407DAC90& t, const bool& b) : tWhere(t), bNew(b) {}
};
template <class T> __forceinline T Least(T a, T b) { return b >= a ? a : b; }
__forceinline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    const unsigned long long nCompare = Least(nLeft, nRight);
    int nResult = 0;
    if (nCompare)
        nResult = memcmp(pLeft, pRight, nCompare);
    if (nResult)
        return nResult;
    return (int)(nLeft - nRight);
}
__forceinline bool Same(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    return CompareText(pLeft, nLeft, pRight, nRight) == 0;
} 
__forceinline unsigned long long HashOf(const Text_141311330& t) { return sub_000000014005F960((unsigned long long)t.pData, t.nSize); }
__forceinline Node_1407DAC90** FindLink(Node_1407DAC90** ppBucket, Node_1407DAC90* pNode, const char* pData, unsigned long long nLength)
{
    while (pNode)
    {
        if (Same(pData, nLength, pNode->tPair.tKey.pData, pNode->tPair.tKey.nSize))
            break;
        ppBucket = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppBucket;
}
struct Map_1407DAC90
{
    unsigned long long nBuckets;            // 0x00
    Node_1407DAC90** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    __forceinline Node_1407DAC90** BucketOf(unsigned long long nHash) const { return &ppBuckets[nHash & (nBuckets - 1)]; }
    __forceinline Node_1407DAC90** End() const { Node_1407DAC90** const pp = ppBuckets; return pp + nBuckets; }
    __forceinline bool Grow()
    {
        if (static_cast<float>(nSize) / static_cast<float>(nBuckets) > fMaxLoadFactor)
        {
            sub_0000000140077F70((Set_140077F70*)this, nBuckets * 2);
            return true;
        }
        return false;
    }
    Inserted_1407DAC90 Emplace(const StringView& tName, Shared_1407DAC90&& tShared);
};

// Adds a value under a name, unless there is one already: then the new one is thrown away again. The result says where
// the value is, and whether it is new.
// 0x00000001407DAC90
Inserted_1407DAC90 Map_1407DAC90::Emplace(const StringView& tName, Shared_1407DAC90&& tShared)
{
    if (!ppBuckets)
        sub_0000000140077F70((Set_140077F70*)this, nBuckets);
    Node_1407DAC90* const pNew = (Node_1407DAC90*)sub_0000000140B3AC60()->Alloc(sizeof(Node_1407DAC90), 16);
    Pair_1407DAC90* const pPair = &pNew->tPair;
    pNew->pNext = nullptr;
    new (pPair) Pair_1407DAC90(tName, (Shared_1407DAC90&&)tShared);
    const unsigned long long nLength = pPair->tKey.nSize;
    const char* const pText = pPair->tKey.pData;
    Node_1407DAC90** ppBucket = BucketOf(sub_000000014005F960((unsigned long long)pText, nLength));
    Node_1407DAC90** const ppLink = FindLink(ppBucket, *ppBucket, pText, nLength);
    Node_1407DAC90* const pFound = *ppLink;
    if (pFound)
    {
        sub_00000001407DAC10((Owner_1407DAC10*)pPair);
        sub_0000000140B3AC60()->Free(pNew);
        return Inserted_1407DAC90(Iterator_1407DAC90(pFound, ppBucket, ppBuckets + nBuckets), false);
    }
    pNew->pNext = nullptr;
    *ppLink = pNew;
    ++nSize;
    if (Grow())
        ppBucket = BucketOf(HashOf(pPair->tKey));
    return Inserted_1407DAC90(Iterator_1407DAC90(pNew, ppBucket, ppBuckets + nBuckets), true);
}
