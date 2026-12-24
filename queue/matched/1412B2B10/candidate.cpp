// iblis: std:c++17
#include <atomic>
#include <new>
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

extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
unsigned long long sub_000000014005F960(const void* pKey, unsigned long long nKeyLength);   // 0x000000014005F960
struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pMap, unsigned long long nRequested);   // 0x0000000140077F70
bool sub_0000000140077410(Set_140077F70* pHash);   // 0x0000000140077410
struct IAllocator { virtual void Slot0(); virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment); };
struct Pair_1412B2B10
{
    Text_141311330 tKey;                    // 0x00
    Text_141311330 tValue;                  // 0x28
};
struct Node_1412B2B10
{
    Node_1412B2B10* pNext;                            // 0x00
    Pair_1412B2B10 tPair;                             // 0x08

    __forceinline Node_1412B2B10(const Pair_1412B2B10& t) : pNext(nullptr), tPair(t) {}
};
struct Iterator
{
    Node_1412B2B10* pNode;                            // 0x00
    Node_1412B2B10** ppBucket;                        // 0x08
    Node_1412B2B10** ppEnd;                           // 0x10

    __forceinline Iterator(Node_1412B2B10* p, Node_1412B2B10** pp, Node_1412B2B10** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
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
__forceinline Node_1412B2B10** FindLink(Node_1412B2B10** ppLink, const Text_141311330& tKey)
{
    Node_1412B2B10* pNode = *ppLink;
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
struct Texts_1412B2B10
{
    unsigned long long nBuckets;            // 0x00
    Node_1412B2B10** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10

    __forceinline Node_1412B2B10** BucketOf(unsigned long long nHash) const { return &ppBuckets[(nBuckets - 1) & nHash]; }
    Inserted Insert(const Pair_1412B2B10& tPair);
};
inline void* operator_new_16(unsigned long long nSize) { return ((IAllocator*)sub_0000000140B3AC60())->Allocate(nSize, 16); }

// Adds a text under a name that isn't there yet. The result says where it is, and whether it is new.
// 0x00000001412B2B10
Inserted Texts_1412B2B10::Insert(const Pair_1412B2B10& tPair)
{
    const unsigned long long nHash = sub_000000014005F960(tPair.tKey.pData, tPair.tKey.nSize);
    if (!ppBuckets)
        sub_0000000140077F70((Set_140077F70*)this, nBuckets);
    Node_1412B2B10** ppBucket = BucketOf(nHash);
    Node_1412B2B10** const ppLink = FindLink(ppBucket, tPair.tKey);
    if (*ppLink)
        return Inserted(Iterator(*ppLink, ppBucket, ppBuckets + nBuckets), false);
    Node_1412B2B10* const pNew = new (operator_new_16(sizeof(Node_1412B2B10))) Node_1412B2B10(tPair);
    *ppLink = pNew;
    ++nSize;
    if (sub_0000000140077410((Set_140077F70*)this))
        ppBucket = BucketOf(nHash);
    return Inserted(Iterator(pNew, ppBucket, ppBuckets + nBuckets), true);
}
