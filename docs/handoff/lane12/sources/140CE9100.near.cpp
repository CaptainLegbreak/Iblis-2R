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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860
struct Hash_1405BBDA0;
struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pHash, unsigned long long nBuckets);   // 0x0000000140086D30
bool sub_0000000140086120(Hash_1405BBDA0* pHash);   // 0x0000000140086120

struct StringView_140CE9100
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_140CE9100(const char* pText) : pData(pText), nSize(*pText ? strlen(pText) : 0) {}
};
struct String_140CE9100
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_140CE9100(const StringView_140CE9100& tText)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), tText.pData, tText.nSize);
    }
    ~String_140CE9100()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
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
    int Compare(unsigned long long nLength, const String_140CE9100& tOther) const { return CompareText(pData, nLength, tOther.pData, tOther.nSize); }
};

struct Node_140CE9100
{
    Node_140CE9100* pNext;                  // 0x00
    String_140CE9100 tKey;                  // 0x08
    unsigned long long nValue;              // 0x30

    Node_140CE9100(const char* pText, const unsigned long long& nNew) : pNext(nullptr), tKey(pText), nValue(nNew) {}
};

struct Iterator_140CE9100
{
    Node_140CE9100* pNode;                  // 0x00
    Node_140CE9100** ppBucket;              // 0x08
    Node_140CE9100** ppEnd;                 // 0x10

    Iterator_140CE9100(Node_140CE9100* pAt, Node_140CE9100** ppAt, Node_140CE9100** ppLast) : pNode(pAt), ppBucket(ppAt), ppEnd(ppLast) {}
};
struct Result_140CE9100
{
    Iterator_140CE9100 tAt;                 // 0x00
    bool bInserted;                         // 0x18

    Result_140CE9100(const Iterator_140CE9100& tNode, bool bNew) : tAt(tNode), bInserted(bNew) {}
};

inline unsigned long long Hash_140CE9100(const String_140CE9100& tKey) { return sub_0000000140064860(tKey.pData, tKey.nSize); }
inline bool Equal_140CE9100(const String_140CE9100& tLeft, unsigned long long nLeft, const String_140CE9100& tRight)
{
    return tLeft.Compare(nLeft, tRight) == 0;
}
inline Node_140CE9100** FindLink_140CE9100(Node_140CE9100** ppLink, const String_140CE9100& tKey, unsigned long long nKeySize)
{
    Node_140CE9100* pNode = *ppLink;
    while (pNode)
    {
        if (Equal_140CE9100(tKey, nKeySize, pNode->tKey))
            break;
        ppLink = &pNode->pNext;
        pNode = *ppLink;
    }
    return ppLink;
}

struct Map_140CE9100
{
    unsigned long long nBucketCount;        // 0x00
    Node_140CE9100** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Result_140CE9100 sub_0000000140CE9100(const char* pText, const unsigned long long& nValue);
};

// 0x0000000140CE9100
Result_140CE9100 Map_140CE9100::sub_0000000140CE9100(const char* pText, const unsigned long long& nValue)
{
    if (!ppBuckets)
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBucketCount);
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    auto pfnAllocate = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    Node_140CE9100* pNew = new (pfnAllocate(pAllocator, sizeof(Node_140CE9100), 16)) Node_140CE9100(pText, nValue);
    const String_140CE9100& tKey = pNew->tKey;
    const unsigned long long nKeySize = tKey.nSize;
    const unsigned long long nIndex = sub_0000000140064860(tKey.pData, nKeySize) & (nBucketCount - 1);
    Node_140CE9100** ppBucket = &ppBuckets[nIndex];
    Node_140CE9100** ppLink = FindLink_140CE9100(ppBucket, tKey, nKeySize);
    Node_140CE9100* pFound = *ppLink;
    if (pFound)
    {
        pNew->~Node_140CE9100();
        sub_0000000140BB4BD0()->Free(pNew);
        return Result_140CE9100(Iterator_140CE9100(pFound, ppBucket, ppBuckets + nBucketCount), false);
    }
    pNew->pNext = pFound;
    *ppLink = pNew;
    ++nSize;
    const bool bGrown = sub_0000000140086120(reinterpret_cast<Hash_1405BBDA0*>(this));
    const unsigned long long nBuckets = nBucketCount;
    Node_140CE9100** ppNow = ppBuckets;
    if (bGrown)
        ppBucket = &ppNow[Hash_140CE9100(pNew->tKey) & (nBuckets - 1)];
    return Result_140CE9100(Iterator_140CE9100(pNew, ppBucket, ppNow + nBuckets), true);
}
