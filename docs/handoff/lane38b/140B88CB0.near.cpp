// iblis: std:c++17
// blz chained hash map keyed by a string: emplace(pair). Returns {iterator, inserted}; a new node goes at the end of its
// chain, and the table doubles when the load factor is exceeded.
#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960

struct String_1400357E0;
struct View_140493180;
String_1400357E0* sub_0000000140493180(String_1400357E0* pString, const View_140493180* pView);   // 0x0000000140493180

// A string with a 0x7C-character buffer of its own.
struct String_140B88CB0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x80];             // 0x18

    __forceinline String_140B88CB0(const String_140B88CB0& tOther)
    {
        sub_0000000140493180((String_1400357E0*)this, (const View_140493180*)&tOther);
    }
};

struct Element_140B88CB0
{
    String_140B88CB0 tName;         // 0x00
    int nValue;                     // 0x98

    __forceinline Element_140B88CB0(const Element_140B88CB0& tOther) : tName(tOther.tName), nValue(tOther.nValue) {}
};

struct Node_140B88CB0
{
    Node_140B88CB0* pNext;          // 0x00
    Element_140B88CB0 tPair;        // 0x08
};

struct Hash_14054D2D0;
void sub_0000000140077F70(Hash_14054D2D0* pHash, unsigned long long nBuckets);   // 0x0000000140077F70

struct Iterator_140B88CB0
{
    Node_140B88CB0* pNode;          // 0x00
    Node_140B88CB0** ppBucket;      // 0x08
    Node_140B88CB0** ppEnd;         // 0x10

    Iterator_140B88CB0(Node_140B88CB0* node, Node_140B88CB0** bucket, Node_140B88CB0** end) : pNode(node), ppBucket(bucket), ppEnd(end) {}
};

struct InsertResult_140B88CB0
{
    Iterator_140B88CB0 it;          // 0x00
    bool bInserted;                 // 0x18

    InsertResult_140B88CB0(const Iterator_140B88CB0& i, bool b) : it(i), bInserted(b) {}
};

inline int Compare(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCommon = nRight >= nLeft ? nLeft : nRight;
    if (nCommon)
    {
        int nResult = memcmp(pLeft, pRight, nCommon);
        if (nResult)
            return nResult;
    }
    return (int)nLeft - (int)nRight;
}

struct Table
{
    unsigned long long nBucketCount;   // 0x00
    Node_140B88CB0** ppBuckets;        // 0x08
    unsigned long long nSize;          // 0x10
    float fMaxLoadFactor;              // 0x18

};
inline bool GrowIfNeeded(Table* p)
{
    if (static_cast<float>(p->nSize) / static_cast<float>(p->nBucketCount) > p->fMaxLoadFactor)
    {
        sub_0000000140077F70((Hash_14054D2D0*)p, p->nBucketCount * 2);
        return true;
    }
    return false;
}

struct Map_140B88CB0 : Table
{
    __forceinline Node_140B88CB0** At(unsigned long long h) { return &ppBuckets[h & (nBucketCount - 1)]; }
    __forceinline unsigned long long HashOf(const String_140B88CB0& t) const { return sub_000000014005F960(t.pData, t.nSize); }
    __forceinline InsertResult_140B88CB0 Make(Node_140B88CB0* n, Node_140B88CB0** b, bool f) { return InsertResult_140B88CB0(Iterator_140B88CB0(n, b, ppBuckets + nBucketCount), f); }
    __forceinline void Init() { if (!ppBuckets) sub_0000000140077F70((Hash_14054D2D0*)this, nBucketCount); }
    __forceinline Node_140B88CB0** FindLink(Node_140B88CB0** ppLink, const String_140B88CB0& tName)
    {
        Node_140B88CB0* pNode = *ppLink;
        if (pNode)
        {
            const char* pText = tName.pData;
            const unsigned long long nLength = tName.nSize;
            do
            {
                if (Compare(pText, nLength, pNode->tPair.tName.pData, pNode->tPair.tName.nSize) == 0)
                    break;
                ppLink = &pNode->pNext;
                pNode = *ppLink;
            } while (pNode);
        }
        return ppLink;
    }
    InsertResult_140B88CB0 Emplace(const Element_140B88CB0& tPair);
};

// 0x0000000140B88CB0
InsertResult_140B88CB0 Map_140B88CB0::Emplace(const Element_140B88CB0& tPair)
{
    const unsigned long long nHash = sub_000000014005F960(tPair.tName.pData, tPair.tName.nSize);
    if (!ppBuckets) sub_0000000140077F70((Hash_14054D2D0*)this, nBucketCount);
    Node_140B88CB0** ppTable = ppBuckets;
    Node_140B88CB0** ppBucket = &ppBuckets[nHash & (nBucketCount - 1)];
    Node_140B88CB0** ppLink = FindLink(ppBucket, tPair.tName);
    if (*ppLink)
        return { { *ppLink, ppBucket, &ppBuckets[nBucketCount] }, false };
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    Node_140B88CB0* pNode = static_cast<Node_140B88CB0*>(pAllocator->Allocate(sizeof(Node_140B88CB0), 16));
    pNode->pNext = nullptr;
    new (&pNode->tPair.tName) String_140B88CB0(tPair.tName); pNode->tPair.nValue = tPair.nValue;
    *ppLink = pNode;
    nSize += 1;
    if (GrowIfNeeded(this))
        ppBucket = &ppBuckets[nHash & (nBucketCount - 1)];
    return InsertResult_140B88CB0(Iterator_140B88CB0(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
