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
__forceinline unsigned long long LengthOf(const char* p)
{
    return *p ? strlen(p) : 0;
}
struct Pair_140085CA0
{
    Text_141311330 tKey;                    // 0x00
    Text_141311330 tValue;                  // 0x28

    __forceinline Pair_140085CA0(const char* const& szKey, const char* const& szValue) : tKey(szKey, LengthOf(szKey)), tValue(szValue, LengthOf(szValue)) {}
};
struct Node_140085CA0
{
    Node_140085CA0* pNext;                            // 0x00
    Pair_140085CA0 tPair;                             // 0x08

    __forceinline Node_140085CA0(const char* const& szKey, const char* const& szValue) : pNext(nullptr), tPair(szKey, szValue) {}
};
struct Iterator
{
    Node_140085CA0* pNode;                            // 0x00
    Node_140085CA0** ppBucket;                        // 0x08
    Node_140085CA0** ppEnd;                           // 0x10

    __forceinline Iterator(Node_140085CA0* p, Node_140085CA0** pp, Node_140085CA0** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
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
__forceinline Node_140085CA0** FindLink(Node_140085CA0** ppFirst, Node_140085CA0* pFirst, const Text_141311330& tKey, unsigned long long nSize)
{
    Held<Node_140085CA0**> tLink;
    tLink.v = ppFirst;
    Held<Node_140085CA0*> tNode;
    tNode.v = pFirst;
#define ppLink tLink.v
#define pNode tNode.v
    while (pNode)
    {
        if (CompareText(tKey.pData, nSize, pNode->tPair.tKey.pData, pNode->tPair.tKey.nSize) == 0)
            break;
        ppLink = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppLink;
#undef ppLink
#undef pNode
}
__forceinline unsigned long long HashOf(const Text_141311330& t) { return sub_000000014005F960(t.pData, t.nSize); }
struct Texts_140085CA0
{
    unsigned long long nBuckets;            // 0x00
    Node_140085CA0** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10

    __forceinline Node_140085CA0** BucketOf(unsigned long long nHash) const { return &ppBuckets[nHash & (nBuckets - 1)]; }
    Inserted Emplace(const char* const& szKey, const char* const& szValue);
};
inline void* operator_new_16(unsigned long long nSize) { return ((IAllocator*)sub_0000000140B3AC60())->Allocate(nSize, 16); }

// Adds a text under a name, unless there is one already: then the new one is thrown away again. The result says where the
// text is, and whether it is new.
// 0x0000000140085CA0
Inserted Texts_140085CA0::Emplace(const char* const& szKey, const char* const& szValue)
{
    if (!ppBuckets)
        sub_0000000140077F70((Set_140077F70*)this, nBuckets);
    Node_140085CA0* const pNew = new (operator_new_16(sizeof(Node_140085CA0))) Node_140085CA0(szKey, szValue);
    const unsigned long long nSize0 = pNew->tPair.tKey.nSize;
    unsigned long long nBucket = sub_000000014005F960(pNew->tPair.tKey.pData, nSize0);
    nBucket &= nBuckets - 1;
    Node_140085CA0* const pFirst = ppBuckets[nBucket];
    Node_140085CA0** ppBucket = &ppBuckets[nBucket];
    Node_140085CA0** const ppLink = FindLink(ppBucket, pFirst, pNew->tPair.tKey, nSize0);
    if (Node_140085CA0* const pOld = *ppLink)
    {
        pNew->~Node_140085CA0();
        sub_0000000140B3AC60()->Free(pNew);
        return Inserted(Iterator(pOld, ppBucket, ppBuckets + nBuckets), false);
    }
    pNew->pNext = nullptr;
    *ppLink = pNew;
    ++nSize;
    const bool bMoved = sub_0000000140077410((Set_140077F70*)this);
    const unsigned long long nCount = nBuckets;
    Node_140085CA0** const ppFirst = ppBuckets;
    if (bMoved)
        ppBucket = &ppFirst[sub_000000014005F960(pNew->tPair.tKey.pData, pNew->tPair.tKey.nSize) & (nCount - 1)];
    return Inserted(Iterator(pNew, ppBucket, ppFirst + nCount), true);
}
