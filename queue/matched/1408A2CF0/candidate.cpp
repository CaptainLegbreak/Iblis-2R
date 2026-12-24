// iblis: std:c++17
#include <atomic>
#include <new>
struct StringView_1404883D0;
struct String_1404883D0;
String_1404883D0* sub_00000001404883D0(String_1404883D0* pString, const StringView_1404883D0* pSource);   // 0x00000001404883D0
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// Text with 128 characters of its own storage; the top bit of the capacity says that it is not owned.
struct Text_1408A2CF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x80];                     // 0x18
    __forceinline Text_1408A2CF0(const Text_1408A2CF0& other) { sub_00000001404883D0((String_1404883D0*)this, (const StringView_1404883D0*)&other); }
};
// The two counts of a shared pointer.
struct Counts_1408A2CF0
{
    virtual void Slot0();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C
};
// Takes a reference only while the object is still alive.
inline bool TryAddRef(Counts_1408A2CF0* pCounts)
{
    int nCount = pCounts->nUses.load();
    while (nCount != 0)
    {
        if (pCounts->nUses.compare_exchange_strong(nCount, nCount + 1))
            return true;
    }
    return false;
}
struct Shared_1408A2CF0
{
    void* pObject;                          // 0x00
    Counts_1408A2CF0* pCounts;              // 0x08
    __forceinline Shared_1408A2CF0(const Shared_1408A2CF0& tOther) : pObject(tOther.pObject), pCounts(tOther.pCounts)
    {
        if (pCounts && !TryAddRef(pCounts))
            pObject = nullptr;
    }
};
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
unsigned long long sub_000000014005F960(const void* pKey, unsigned long long nKeyLength);   // 0x000000014005F960
struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pMap, unsigned long long nRequested);   // 0x0000000140077F70
bool sub_0000000140077410(Set_140077F70* pHash);   // 0x0000000140077410
struct IAllocator { virtual void Slot0(); virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment); };
struct Pair_1408A2CF0
{
    __forceinline Pair_1408A2CF0(const Pair_1408A2CF0& t) : tKey(t.tKey), tValue(t.tValue) {}
    Text_1408A2CF0 tKey;                    // 0x00
    Shared_1408A2CF0 tValue;                // 0x98
};
struct Node_1408A2CF0
{
    Node_1408A2CF0* pNext;                            // 0x00
    Pair_1408A2CF0 tPair;                             // 0x08

    __forceinline Node_1408A2CF0(const Pair_1408A2CF0& t) : pNext(nullptr), tPair(t) {}
};
struct Iterator
{
    Node_1408A2CF0* pNode;                            // 0x00
    Node_1408A2CF0** ppBucket;                        // 0x08
    Node_1408A2CF0** ppEnd;                           // 0x10

    __forceinline Iterator(Node_1408A2CF0* p, Node_1408A2CF0** pp, Node_1408A2CF0** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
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
__forceinline Node_1408A2CF0** FindLink(Node_1408A2CF0** ppLink, const Text_1408A2CF0& tKey)
{
    Node_1408A2CF0* pNode = *ppLink;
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
struct Texts_1408A2CF0
{
    unsigned long long nBuckets;            // 0x00
    Node_1408A2CF0** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10

    __forceinline Node_1408A2CF0** BucketOf(unsigned long long nHash) const { return &ppBuckets[(nBuckets - 1) & nHash]; }
    Inserted Insert(const Pair_1408A2CF0& tPair);
};
inline void* operator_new_16(unsigned long long nSize) { return ((IAllocator*)sub_0000000140B3AC60())->Allocate(nSize, 16); }

// Adds an object under a name that isn't there yet. The result says where it is, and whether it is new.
// 0x00000001408A2CF0
Inserted Texts_1408A2CF0::Insert(const Pair_1408A2CF0& tPair)
{
    const unsigned long long nHash = sub_000000014005F960(tPair.tKey.pData, tPair.tKey.nSize);
    if (!ppBuckets)
        sub_0000000140077F70((Set_140077F70*)this, nBuckets);
    Node_1408A2CF0** ppBucket = BucketOf(nHash);
    Node_1408A2CF0** const ppLink = FindLink(ppBucket, tPair.tKey);
    if (*ppLink)
        return Inserted(Iterator(*ppLink, ppBucket, ppBuckets + nBuckets), false);
    Node_1408A2CF0* const pNew = new (operator_new_16(sizeof(Node_1408A2CF0))) Node_1408A2CF0(tPair);
    *ppLink = pNew;
    ++nSize;
    if (sub_0000000140077410((Set_140077F70*)this))
        ppBucket = BucketOf(nHash);
    return Inserted(Iterator(pNew, ppBucket, ppBuckets + nBuckets), true);
}
