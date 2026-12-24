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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct TextView_140142FB0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct String_140142FB0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the storage is not owned
    char aBuffer[16];                       // 0x18

    String_140142FB0(const TextView_140142FB0& t) { sub_000000014005CDB0((String_1400357E0*)this, t.pData, t.nSize); }
    ~String_140142FB0()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Entry_140142FB0
{
    String_140142FB0 tKey;                  // 0x00
    void* pValue;                           // 0x28

    Entry_140142FB0(const TextView_140142FB0& tText, void* const& p) : tKey(tText), pValue(p) {}
};

struct Node_140142FB0
{
    Node_140142FB0* pNext;                  // 0x00
    Entry_140142FB0 tEntry;                 // 0x08
};

struct Hash_14054D2D0;
void sub_0000000140077F70(Hash_14054D2D0* pHash, unsigned long long nBuckets);   // 0x0000000140077F70
bool sub_0000000140077410(Hash_14054D2D0* pHash);   // 0x0000000140077410

struct Iterator_140142FB0
{
    Node_140142FB0* pNode;                  // 0x00
    Node_140142FB0** ppBucket;              // 0x08
    Node_140142FB0** ppEnd;                 // 0x10

    Iterator_140142FB0(Node_140142FB0* p, Node_140142FB0** pp, Node_140142FB0** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
};

struct InsertResult_140142FB0
{
    Iterator_140142FB0 tWhere;              // 0x00
    bool bInserted;                         // 0x18

    InsertResult_140142FB0(const Iterator_140142FB0& t, bool b) : tWhere(t), bInserted(b) {}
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

struct Map_140142FB0
{
    unsigned long long nBuckets;            // 0x00
    Node_140142FB0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Node_140142FB0** Bucket(const String_140142FB0& tKey) { return &ppBuckets[sub_000000014005F960(tKey.pData, tKey.nSize) & (nBuckets - 1)]; }
    Iterator_140142FB0 At(Node_140142FB0* pNode, Node_140142FB0** ppBucket) { return Iterator_140142FB0(pNode, ppBucket, ppBuckets + nBuckets); }

    InsertResult_140142FB0 Emplace(const TextView_140142FB0& tText, void* const& pValue);
};

// Walks a bucket's chain to the link that points at the node with the key, or to the chain's last link
// (0x0000000140064A60, inlined).
inline Node_140142FB0** FindLink_140142FB0(Node_140142FB0** ppBucket, const String_140142FB0* pKey)
{
    Node_140142FB0* pNode = *ppBucket;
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

// 0x0000000140142FB0
InsertResult_140142FB0 Map_140142FB0::Emplace(const TextView_140142FB0& tText, void* const& pValue)
{
    if (!ppBuckets)
        sub_0000000140077F70((Hash_14054D2D0*)this, nBuckets);
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    Node_140142FB0* pNode = (Node_140142FB0*)pAllocator->Allocate(sizeof(Node_140142FB0), 16);
    pNode->pNext = nullptr;
    ::new (&pNode->tEntry) Entry_140142FB0(tText, pValue);
    Node_140142FB0** ppBucket = Bucket(pNode->tEntry.tKey);
    Node_140142FB0** ppLink = FindLink_140142FB0(ppBucket, &pNode->tEntry.tKey);
    Node_140142FB0* pFound = *ppLink;
    if (pFound)
    {
        pNode->tEntry.~Entry_140142FB0();
        sub_0000000140B3AC60()->Free(pNode);
        return InsertResult_140142FB0(At(pFound, ppBucket), false);
    }
    pNode->pNext = nullptr;
    *ppLink = pNode;
    ++nSize;
    if (sub_0000000140077410((Hash_14054D2D0*)this))
        ppBucket = Bucket(pNode->tEntry.tKey);
    return InsertResult_140142FB0(At(pNode, ppBucket), true);
}
