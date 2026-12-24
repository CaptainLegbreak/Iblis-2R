// iblis: std:c++17
#include <atomic>
#include <new>
struct StringView_1404D4AF0;
struct String_1404D4AF0;
String_1404D4AF0* sub_00000001404D4AF0(String_1404D4AF0* pString, const StringView_1404D4AF0* pSource);   // 0x00000001404D4AF0
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// Text with 128 characters of its own storage; the top bit of the capacity says that it is not owned.
struct Text_140914310
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x80];                     // 0x18
    __forceinline Text_140914310(const Text_140914310& other) { sub_00000001404D4AF0((String_1404D4AF0*)this, (const StringView_1404D4AF0*)&other); }
};
// The two counts of a shared pointer.
struct Counts_140914310
{
    virtual void Slot0();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C
};
// Takes a reference only while the object is still alive.
inline bool TryAddRef(Counts_140914310* pCounts)
{
    int nCount = pCounts->nUses.load();
    while (nCount != 0)
    {
        if (pCounts->nUses.compare_exchange_strong(nCount, nCount + 1))
            return true;
    }
    return false;
}
struct Shared_140914310
{
    void* pObject;                          // 0x00
    Counts_140914310* pCounts;              // 0x08
    __forceinline Shared_140914310(const Shared_140914310& tOther) : pObject(tOther.pObject), pCounts(tOther.pCounts)
    {
        if (pCounts && !TryAddRef(pCounts))
            pObject = nullptr;
    }
};
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
unsigned long long sub_0000000140064860(const void* pKey, unsigned long long nKeyLength);   // 0x0000000140064860
struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pMap, unsigned long long nRequested);   // 0x0000000140086D30
bool sub_0000000140086120(Set_140086D30* pHash);   // 0x0000000140086120
struct IAllocator { virtual void Slot0(); virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment); };
struct Pair_140914310
{
    __forceinline Pair_140914310(const Pair_140914310& t) : tKey(t.tKey), tValue(t.tValue) {}
    Text_140914310 tKey;                    // 0x00
    Shared_140914310 tValue;                // 0x98
};
struct Node_140914310
{
    Node_140914310* pNext;                            // 0x00
    Pair_140914310 tPair;                             // 0x08

    __forceinline Node_140914310(const Pair_140914310& t) : pNext(nullptr), tPair(t) {}
};
struct Iterator
{
    Node_140914310* pNode;                            // 0x00
    Node_140914310** ppBucket;                        // 0x08
    Node_140914310** ppEnd;                           // 0x10

    __forceinline Iterator(Node_140914310* p, Node_140914310** pp, Node_140914310** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
};
struct Inserted
{
    Iterator tWhere;                        // 0x00
    bool bNew;                              // 0x18

    __forceinline Inserted(const Iterator& t, const bool& b) : tWhere(t), bNew(b) {}
};
__forceinline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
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
__forceinline Node_140914310** FindLink(Node_140914310** ppLink, const Text_140914310& tKey)
{
    Node_140914310* pNode = *ppLink;
    if (pNode)
    {
        unsigned long long nSize = tKey.nSize;
        const char* pData = tKey.pData;
        do
        {
            if (CompareText(pData, nSize, pNode->tPair.tKey.pData, pNode->tPair.tKey.nSize) == 0)
                break;
            ppLink = &pNode->pNext;
            pNode = pNode->pNext;
        } while (pNode);
    }
    return ppLink;
}
struct Texts_140914310
{
    unsigned long long nBuckets;            // 0x00
    Node_140914310** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10

    __forceinline Node_140914310** BucketOf(unsigned long long nHash) const { return &ppBuckets[(nBuckets - 1) & nHash]; }
    Inserted Insert(const Pair_140914310& tPair);
};
inline void* operator_new_16(unsigned long long nSize) { return ((IAllocator*)sub_0000000140BB4BD0())->Allocate(nSize, 16); }

// Adds an object under a name that isn't there yet. The result says where it is, and whether it is new.
// 0x0000000140914310
Inserted Texts_140914310::Insert(const Pair_140914310& tPair)
{
    const unsigned long long nHash = sub_0000000140064860(tPair.tKey.pData, tPair.tKey.nSize);
    if (!ppBuckets)
        sub_0000000140086D30((Set_140086D30*)this, nBuckets);
    Node_140914310** ppBucket = BucketOf(nHash);
    Node_140914310** const ppLink = FindLink(ppBucket, tPair.tKey);
    if (*ppLink)
        return Inserted(Iterator(*ppLink, ppBucket, ppBuckets + nBuckets), false);
    Node_140914310* const pNew = new (operator_new_16(sizeof(Node_140914310))) Node_140914310(tPair);
    *ppLink = pNew;
    ++nSize;
    if (sub_0000000140086120((Set_140086D30*)this))
        ppBucket = BucketOf(nHash);
    return Inserted(Iterator(pNew, ppBucket, ppBuckets + nBuckets), true);
}
