// iblis: std:c++17
#include <new>
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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
bool sub_0000000140077410(Set_140077F70* pHash);   // 0x0000000140077410
struct Pair_1401569D0
{
    Text_141311330 tKey;                    // 0x00
    int nValue;                            // 0x28

    __forceinline Pair_1401569D0(const StringView& tName, const int& nNewValue) : tKey(tName), nValue(nNewValue) {}
};
struct Node_1401569D0
{
    Node_1401569D0* pNext;                  // 0x00
    Pair_1401569D0 tPair;                   // 0x08
};
struct Iterator_1401569D0
{
    Node_1401569D0* pNode;                  // 0x00
    Node_1401569D0** ppBucket;              // 0x08
    Node_1401569D0** ppEnd;                 // 0x10

    __forceinline Iterator_1401569D0(Node_1401569D0* p, Node_1401569D0** pp, Node_1401569D0** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
};
struct Inserted_1401569D0
{
    Iterator_1401569D0 tWhere;              // 0x00
    bool bNew;                              // 0x18

    __forceinline Inserted_1401569D0(const Iterator_1401569D0& t, const bool& b) : tWhere(t), bNew(b) {}
};
template <class T> __forceinline T Least(T a, T b) { return b >= a ? a : b; }
__forceinline int CompareText(const char* pLeft, const unsigned long long& nLeft, const char* pRight, const unsigned long long& nRight)
{
    const unsigned long long nCompare = Least(nLeft, nRight);
    if (nCompare)
    {
        const int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)(nLeft - nRight);
}
__forceinline bool Same(const char* const& pLeft, const unsigned long long& nLeft, const char* const& pRight, const unsigned long long& nRight)
{
    return CompareText(pLeft, nLeft, pRight, nRight) == 0;
}
__forceinline unsigned long long HashOf(const Text_141311330& t) { return sub_000000014005F960((unsigned long long)t.pData, t.nSize); }
__forceinline Node_1401569D0** FindLink(Node_1401569D0** ppBucket, Node_1401569D0* pNode, const Pair_1401569D0& tPair, unsigned long long nLength)
{
    while (pNode)
    {
        if (Same(tPair.tKey.pData, nLength, pNode->tPair.tKey.pData, pNode->tPair.tKey.nSize))
            break;
        ppBucket = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppBucket;
}
struct Map_1401569D0
{
    unsigned long long nBuckets;            // 0x00
    Node_1401569D0** ppBuckets;                         // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    __forceinline Node_1401569D0** BucketOf(unsigned long long nHash) const { return &ppBuckets[nHash & (nBuckets - 1)]; }
    Inserted_1401569D0 Emplace(const StringView& tName, const int& nNewValue);
};

// Adds a value under a name, unless there is one already: then the new one is thrown away again. The result says where
// the value is, and whether it is new.
// 0x00000001401569D0
Inserted_1401569D0 Map_1401569D0::Emplace(const StringView& tName, const int& nNewValue)
{
    if (!ppBuckets)
        sub_0000000140077F70((Set_140077F70*)this, nBuckets);
    Node_1401569D0* const pNew = (Node_1401569D0*)sub_0000000140B3AC60()->Alloc(sizeof(Node_1401569D0), 16);
    Pair_1401569D0* const pPair = &pNew->tPair;
    pNew->pNext = nullptr;
    new (pPair) Pair_1401569D0(tName, nNewValue);
    const unsigned long long nLength = pPair->tKey.nSize;
    Node_1401569D0** ppBucket = BucketOf(HashOf(pPair->tKey));
    Node_1401569D0** const ppLink = FindLink(ppBucket, *ppBucket, *pPair, nLength);
    Node_1401569D0* const pFound = *ppLink;
    if (pFound)
    {
        pNew->~Node_1401569D0();
        sub_0000000140B3AC60()->Free(pNew);
        return Inserted_1401569D0(Iterator_1401569D0(pFound, ppBucket, ppBuckets + nBuckets), false);
    }
    pNew->pNext = nullptr;
    *ppLink = pNew;
    ++nSize;
    if (sub_0000000140077410((Set_140077F70*)this))
        ppBucket = BucketOf(HashOf(pPair->tKey));
    return Inserted_1401569D0(Iterator_1401569D0(pNew, ppBucket, ppBuckets + nBuckets), true);
}
