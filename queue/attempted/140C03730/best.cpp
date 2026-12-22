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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860

struct String_140035890;
struct View_1404DF960;
String_140035890* sub_00000001404DF960(String_140035890* pString, const View_1404DF960* pView);   // 0x00000001404DF960

// A string with a 0x7C-character buffer of its own.
struct String_140C03730
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x80];             // 0x18

    __forceinline String_140C03730(const String_140C03730& tOther)
    {
        sub_00000001404DF960((String_140035890*)this, (const View_1404DF960*)&tOther);
    }
};

struct Element_140C03730
{
    String_140C03730 tName;         // 0x00
    int nValue;                     // 0x98

    __forceinline Element_140C03730(const Element_140C03730& tOther) : tName(tOther.tName), nValue(tOther.nValue) {}
};

struct Node_140C03730
{
    Node_140C03730* pNext;          // 0x00
    Element_140C03730 tPair;        // 0x08
};

struct Hash_1405BBDA0;
void sub_0000000140086D30(Hash_1405BBDA0* pHash, unsigned long long nBuckets);   // 0x0000000140086D30

struct Iterator_140C03730
{
    Node_140C03730* pNode;          // 0x00
    Node_140C03730** ppBucket;      // 0x08
    Node_140C03730** ppEnd;         // 0x10

    Iterator_140C03730(Node_140C03730* node, Node_140C03730** bucket, Node_140C03730** end) : pNode(node), ppBucket(bucket), ppEnd(end) {}
};

struct InsertResult_140C03730
{
    Iterator_140C03730 it;          // 0x00
    bool bInserted;                 // 0x18

    InsertResult_140C03730(const Iterator_140C03730& i, bool b) : it(i), bInserted(b) {}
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
    Node_140C03730** ppBuckets;        // 0x08
    unsigned long long nSize;          // 0x10
    float fMaxLoadFactor;              // 0x18

};
inline bool GrowIfNeeded(Table* p)
{
    if (static_cast<float>(p->nSize) / static_cast<float>(p->nBucketCount) > p->fMaxLoadFactor)
    {
        sub_0000000140086D30((Hash_1405BBDA0*)p, p->nBucketCount * 2);
        return true;
    }
    return false;
}

struct Map_140C03730 : Table
{
    __forceinline Node_140C03730** At(unsigned long long h) { return &ppBuckets[h & (nBucketCount - 1)]; }
    __forceinline unsigned long long HashOf(const String_140C03730& t) const { return sub_0000000140064860(t.pData, t.nSize); }
    __forceinline InsertResult_140C03730 Make(Node_140C03730* n, Node_140C03730** b, bool f) { return InsertResult_140C03730(Iterator_140C03730(n, b, ppBuckets + nBucketCount), f); }
    __forceinline void Init() { if (!ppBuckets) sub_0000000140086D30((Hash_1405BBDA0*)this, nBucketCount); }
    __forceinline Node_140C03730** FindLink(Node_140C03730** ppLink, const String_140C03730& tName)
    {
        Node_140C03730* pNode = *ppLink;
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
    InsertResult_140C03730 Emplace(const Element_140C03730& tPair);
};

// 0x0000000140C03730
InsertResult_140C03730 Map_140C03730::Emplace(const Element_140C03730& tPair)
{
    const unsigned long long nHash = sub_0000000140064860(tPair.tName.pData, tPair.tName.nSize);
    if (!ppBuckets) sub_0000000140086D30((Hash_1405BBDA0*)this, nBucketCount);
    Node_140C03730** ppTable = ppBuckets;
    Node_140C03730** ppBucket = &ppBuckets[nHash & (nBucketCount - 1)];
    Node_140C03730** ppLink = FindLink(ppBucket, tPair.tName);
    if (*ppLink)
        return { { *ppLink, ppBucket, &ppBuckets[nBucketCount] }, false };
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    Node_140C03730* pNode = static_cast<Node_140C03730*>(pAllocator->Allocate(sizeof(Node_140C03730), 16));
    pNode->pNext = nullptr;
    new (&pNode->tPair.tName) String_140C03730(tPair.tName); pNode->tPair.nValue = tPair.nValue;
    *ppLink = pNode;
    nSize += 1;
    if (GrowIfNeeded(this))
        ppBucket = &ppBuckets[nHash & (nBucketCount - 1)];
    return InsertResult_140C03730(Iterator_140C03730(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
