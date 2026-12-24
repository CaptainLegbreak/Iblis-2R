// Inserts a name and a 64-bit value into a chained hash table: builds the node first, looks for an equal key in its
// bucket, and either throws the new node away or links it at the end of the chain and grows the table when needed.
#include <cstring>
#include <new>

typedef unsigned long long uint64_t;
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
uint64_t sub_000000014005F960(const void* key, uint64_t len);   // 0x000000014005F960
struct Hash_14054D2D0;
struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pHash, unsigned long long nBuckets);   // 0x0000000140077F70
bool sub_0000000140077410(Hash_14054D2D0* pHash);   // 0x0000000140077410

struct StringView_140C685F0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_140C685F0(const char* pText) : pData(pText), nSize(*pText ? strlen(pText) : 0) {}
};
struct String_140C685F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_140C685F0(const StringView_140C685F0& tText)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), tText.pData, tText.nSize);
    }
    ~String_140C685F0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    static int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
    {
        unsigned long long nCompare = nRight >= nLeft ? nLeft : nRight;
        if (nCompare)
        {
            int nResult = memcmp(pLeft, pRight, nCompare);
            if (nResult)
                return nResult;
        }
        return (int)(nLeft - nRight);
    }
    int Compare(unsigned long long nLength, const String_140C685F0& tOther) const { return CompareText(pData, nLength, tOther.pData, tOther.nSize); }
};

struct Node_140C685F0
{
    Node_140C685F0* pNext;                  // 0x00
    String_140C685F0 tKey;                  // 0x08
    unsigned long long nValue;              // 0x30

    Node_140C685F0(const char* pText, const unsigned long long& nNew) : pNext(nullptr), tKey(pText), nValue(nNew) {}
};

struct Iterator_140C685F0
{
    Node_140C685F0* pNode;                  // 0x00
    Node_140C685F0** ppBucket;              // 0x08
    Node_140C685F0** ppEnd;                 // 0x10

    Iterator_140C685F0(Node_140C685F0* pAt, Node_140C685F0** ppAt, Node_140C685F0** ppLast) : pNode(pAt), ppBucket(ppAt), ppEnd(ppLast) {}
};
struct Result_140C685F0
{
    Iterator_140C685F0 tAt;                 // 0x00
    bool bInserted;                         // 0x18

    Result_140C685F0(const Iterator_140C685F0& tNode, bool bNew) : tAt(tNode), bInserted(bNew) {}
};

inline unsigned long long Hash_140C685F0(const String_140C685F0& tKey) { return sub_000000014005F960(tKey.pData, tKey.nSize); }
inline bool Equal_140C685F0(const String_140C685F0& tLeft, unsigned long long nLeft, const String_140C685F0& tRight)
{
    return tLeft.Compare(nLeft, tRight) == 0;
}
inline Node_140C685F0** FindLink_140C685F0(Node_140C685F0** ppLink, const String_140C685F0& tKey, unsigned long long nKeySize)
{
    Node_140C685F0* pNode = *ppLink;
    while (pNode)
    {
        if (Equal_140C685F0(tKey, nKeySize, pNode->tKey))
            break;
        ppLink = &pNode->pNext;
        pNode = *ppLink;
    }
    return ppLink;
}

struct Map_140C685F0
{
    unsigned long long nBucketCount;        // 0x00
    Node_140C685F0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Result_140C685F0 sub_0000000140C685F0(const char* pText, const unsigned long long& nValue);
};

// 0x0000000140C685F0
Result_140C685F0 Map_140C685F0::sub_0000000140C685F0(const char* pText, const unsigned long long& nValue)
{
    if (!ppBuckets)
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(this), nBucketCount);
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    auto pfnAllocate = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    Node_140C685F0* pNew = new (pfnAllocate(pAllocator, sizeof(Node_140C685F0), 16)) Node_140C685F0(pText, nValue);
    const String_140C685F0& tKey = pNew->tKey;
    const unsigned long long nKeySize = tKey.nSize;
    const unsigned long long nIndex = sub_000000014005F960(tKey.pData, nKeySize) & (nBucketCount - 1);
    Node_140C685F0** ppBucket = &ppBuckets[nIndex];
    Node_140C685F0** ppLink = FindLink_140C685F0(ppBucket, tKey, nKeySize);
    Node_140C685F0* pFound = *ppLink;
    if (pFound)
    {
        pNew->~Node_140C685F0();
        sub_0000000140B3AC60()->Free(pNew);
        return Result_140C685F0(Iterator_140C685F0(pFound, ppBucket, ppBuckets + nBucketCount), false);
    }
    pNew->pNext = pFound;
    *ppLink = pNew;
    ++nSize;
    const bool bGrown = sub_0000000140077410(reinterpret_cast<Hash_14054D2D0*>(this));
    const unsigned long long nBuckets = nBucketCount;
    Node_140C685F0** ppNow = ppBuckets;
    if (bGrown)
        ppBucket = &ppNow[Hash_140C685F0(pNew->tKey) & (nBuckets - 1)];
    return Result_140C685F0(Iterator_140C685F0(pNew, ppBucket, ppNow + nBuckets), true);
}
