// iblis: std:c++17
#include <atomic>
#include <new>
// A string with its own storage.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1413A0190() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_1413A0190(const Text_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_1413A0190()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};

extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
unsigned long long sub_0000000140064860(const void* pKey, unsigned long long nKeyLength);   // 0x0000000140064860
struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pMap, unsigned long long nRequested);   // 0x0000000140086D30
bool sub_0000000140095600(Set_140086D30* pHash);   // 0x0000000140095600
struct IAllocator { virtual void Slot0(); virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment); };
struct Pair_1413395C0
{
    Text_1413A0190 tKey;                    // 0x00
    Text_1413A0190 tValue;                  // 0x28
};
struct Node_1413395C0
{
    Node_1413395C0* pNext;                            // 0x00
    Pair_1413395C0 tPair;                             // 0x08

    __forceinline Node_1413395C0(const Pair_1413395C0& t) : pNext(nullptr), tPair(t) {}
};
struct Iterator
{
    Node_1413395C0* pNode;                            // 0x00
    Node_1413395C0** ppBucket;                        // 0x08
    Node_1413395C0** ppEnd;                           // 0x10

    __forceinline Iterator(Node_1413395C0* p, Node_1413395C0** pp, Node_1413395C0** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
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
__forceinline Node_1413395C0** FindLink(Node_1413395C0** ppLink, const Text_1413A0190& tKey)
{
    Node_1413395C0* pNode = *ppLink;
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
struct Texts_1413395C0
{
    unsigned long long nBuckets;            // 0x00
    Node_1413395C0** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10

    __forceinline Node_1413395C0** BucketOf(unsigned long long nHash) const { return &ppBuckets[(nBuckets - 1) & nHash]; }
    Inserted Insert(const Pair_1413395C0& tPair);
};
inline void* operator_new_16(unsigned long long nSize) { return ((IAllocator*)sub_0000000140BB4BD0())->Allocate(nSize, 16); }

// Adds a text under a name that isn't there yet. The result says where it is, and whether it is new.
// 0x00000001413395C0
Inserted Texts_1413395C0::Insert(const Pair_1413395C0& tPair)
{
    const unsigned long long nHash = sub_0000000140064860(tPair.tKey.pData, tPair.tKey.nSize);
    if (!ppBuckets)
        sub_0000000140086D30((Set_140086D30*)this, nBuckets);
    Node_1413395C0** ppBucket = BucketOf(nHash);
    Node_1413395C0** const ppLink = FindLink(ppBucket, tPair.tKey);
    if (*ppLink)
        return Inserted(Iterator(*ppLink, ppBucket, ppBuckets + nBuckets), false);
    Node_1413395C0* const pNew = new (operator_new_16(sizeof(Node_1413395C0))) Node_1413395C0(tPair);
    *ppLink = pNew;
    ++nSize;
    if (sub_0000000140095600((Set_140086D30*)this))
        ppBucket = BucketOf(nHash);
    return Inserted(Iterator(pNew, ppBucket, ppBuckets + nBuckets), true);
}
