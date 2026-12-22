// Emplaces a value under a text key in a chained hash map: the node is built first and thrown away again when the key is
// there already. Reports the node, its bucket, the end of the buckets and whether the value was added.
#include <string.h>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct TextView_140171750
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct String_140171750
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the storage is not owned
    char aBuffer[16];                       // 0x18

    String_140171750(const TextView_140171750& t) { sub_000000014005CDA0((String_140035890*)this, t.pData, t.nSize); }
    ~String_140171750()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Entry_140171750
{
    String_140171750 tKey;                  // 0x00
    void* pValue;                           // 0x28

    Entry_140171750(const TextView_140171750& tText, void* const& p) : tKey(tText), pValue(p) {}
};

struct Node_140171750
{
    Node_140171750* pNext;                  // 0x00
    Entry_140171750 tEntry;                 // 0x08
};

struct Hash_1405BBDA0;
void sub_0000000140086D30(Hash_1405BBDA0* pHash, unsigned long long nBuckets);   // 0x0000000140086D30
bool sub_0000000140086120(Hash_1405BBDA0* pHash);   // 0x0000000140086120

struct Iterator_140171750
{
    Node_140171750* pNode;                  // 0x00
    Node_140171750** ppBucket;              // 0x08
    Node_140171750** ppEnd;                 // 0x10

    Iterator_140171750(Node_140171750* p, Node_140171750** pp, Node_140171750** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
};

struct InsertResult_140171750
{
    Iterator_140171750 tWhere;              // 0x00
    bool bInserted;                         // 0x18

    InsertResult_140171750(const Iterator_140171750& t, bool b) : tWhere(t), bInserted(b) {}
};

inline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCompare = nLeft;
    if (nRight < nLeft)
        nCompare = nRight;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)(nLeft - nRight);
}

struct Map_140171750
{
    unsigned long long nBuckets;            // 0x00
    Node_140171750** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Node_140171750** Bucket(const String_140171750& tKey) { return &ppBuckets[sub_0000000140064860(tKey.pData, tKey.nSize) & (nBuckets - 1)]; }
    Iterator_140171750 At(Node_140171750* pNode, Node_140171750** ppBucket) { return Iterator_140171750(pNode, ppBucket, ppBuckets + nBuckets); }

    InsertResult_140171750 Emplace(const TextView_140171750& tText, void* const& pValue);
};

// Walks a bucket's chain to the link that points at the node with the key, or to the chain's last link
// (0x0000000140069FB0, inlined).
inline Node_140171750** FindLink_140171750(Node_140171750** ppBucket, const String_140171750* pKey)
{
    Node_140171750* pNode = *ppBucket;
    if (pNode)
    {
        unsigned long long nSize = pKey->nSize;
        const char* pData = pKey->pData;
        do
        {
            if (CompareText(pData, nSize, pNode->tEntry.tKey.pData, pNode->tEntry.tKey.nSize) == 0)
                break;
            ppBucket = &pNode->pNext;
            pNode = pNode->pNext;
        } while (pNode);
    }
    return ppBucket;
}

// 0x0000000140171750
InsertResult_140171750 Map_140171750::Emplace(const TextView_140171750& tText, void* const& pValue)
{
    if (!ppBuckets)
        sub_0000000140086D30((Hash_1405BBDA0*)this, nBuckets);
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    Node_140171750* pNode = (Node_140171750*)pAllocator->Allocate(sizeof(Node_140171750), 16);
    pNode->pNext = nullptr;
    ::new (&pNode->tEntry) Entry_140171750(tText, pValue);
    Node_140171750** ppBucket = Bucket(pNode->tEntry.tKey);
    Node_140171750** ppLink = FindLink_140171750(ppBucket, &pNode->tEntry.tKey);
    Node_140171750* pFound = *ppLink;
    if (pFound)
    {
        pNode->tEntry.~Entry_140171750();
        sub_0000000140BB4BD0()->Free(pNode);
        return InsertResult_140171750(At(pFound, ppBucket), false);
    }
    pNode->pNext = nullptr;
    *ppLink = pNode;
    ++nSize;
    if (sub_0000000140086120((Hash_1405BBDA0*)this))
        ppBucket = Bucket(pNode->tEntry.tKey);
    return InsertResult_140171750(At(pNode, ppBucket), true);
}
