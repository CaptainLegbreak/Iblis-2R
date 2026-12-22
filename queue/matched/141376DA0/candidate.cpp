extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_141376DA0;
typedef void* (*AllocFn_141376DA0)(Allocator_141376DA0* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_141376DA0
{
    void* pfnSlot0;                         // 0x00
    AllocFn_141376DA0 pfnAlloc;             // 0x08
};
struct Allocator_141376DA0
{
    AllocatorVtbl_141376DA0* pVtbl;         // 0x00
};

#include <new>
struct String_140CA9E50
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
struct String_000000014005D060
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
};
unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860
struct Node_140CA9E50;
// The first argument is never read (LTCG drops its setup), so what the original passed there is not known.
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0
struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pMap, unsigned long long nRequested);   // 0x0000000140086D30

struct Value_141376DA0
{
    int n0x00;                                  // 0x00
    int n0x04;                                  // 0x04
    int n0x08;                                  // 0x08
    String_000000014005D060 s0x10;              // 0x10
    unsigned long long n0x38;                   // 0x38
    unsigned long long n0x40;                   // 0x40
    unsigned long long n0x48;                   // 0x48
    int n0x50;                                  // 0x50
    String_000000014005D060 s0x58;              // 0x58
    bool b0x80;                                 // 0x80
};
struct Entry_141376DA0
{
    String_000000014005D060 sName;              // 0x00
    Value_141376DA0 tValue;                     // 0x28
};
struct Node_141376DA0
{
    Node_141376DA0* pNext;                      // 0x00
    Entry_141376DA0 tEntry;                     // 0x08
};
struct Iterator_141376DA0
{
    Node_141376DA0* pNode;                      // 0x00
    Node_141376DA0** ppBucket;                  // 0x08
    Node_141376DA0** ppEnd;                     // 0x10

    Iterator_141376DA0(Node_141376DA0* pN, Node_141376DA0** ppB, Node_141376DA0** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
};
struct InsertResult_141376DA0
{
    Iterator_141376DA0 tIt;                     // 0x00
    bool bInserted;                             // 0x18

    InsertResult_141376DA0(const Iterator_141376DA0& it, bool b) : tIt(it), bInserted(b) {}
};
// A chained hash map with a power-of-two bucket count.
struct Map_141376DA0
{
    unsigned long long nBuckets;                // 0x00
    Node_141376DA0** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18

    InsertResult_141376DA0 Insert(Entry_141376DA0&& tEntry);
};

// Moves an entry into the map when its name isn't there: the iterator is where the name is, the flag whether it was new.
// 0x0000000141376DA0
InsertResult_141376DA0 Map_141376DA0::Insert(Entry_141376DA0&& tEntry)
{
    Node_141376DA0** ppFirst = ppBuckets;
    if (!ppFirst)
    {
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBuckets);
        ppFirst = ppBuckets;
    }
    const unsigned long long nCount = nBuckets;
    const unsigned long long nBucket = sub_0000000140064860(tEntry.sName.pData, tEntry.sName.nSize) & (nCount - 1);
    Node_141376DA0** ppBucket = &ppFirst[nBucket];
    Node_141376DA0** ppSlot = reinterpret_cast<Node_141376DA0**>(sub_0000000140069FB0(0, reinterpret_cast<Node_140CA9E50**>(ppBucket), reinterpret_cast<const String_140CA9E50*>(&tEntry.sName)));
    if (*ppSlot)
        return InsertResult_141376DA0(Iterator_141376DA0(*ppSlot, ppBucket, ppFirst + nCount), false);
    Allocator_141376DA0* pAllocator = (Allocator_141376DA0*)sub_0000000140BB4BD0();
    AllocFn_141376DA0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_141376DA0* pNode = (Node_141376DA0*)pfnAlloc(pAllocator, sizeof(Node_141376DA0), 0x10);
    pNode->pNext = nullptr;
    ::new (static_cast<void*>(&pNode->tEntry)) Entry_141376DA0(static_cast<Entry_141376DA0&&>(tEntry));
    *ppSlot = pNode;
    ++nSize;
    unsigned long long nNow = nBuckets;
    if (static_cast<float>(nSize) / static_cast<float>(nNow) > fMaxLoadFactor)
    {
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nNow * 2);
        const unsigned long long nLength = tEntry.sName.nSize;
        const char* pName = tEntry.sName.pData;
        _ReadWriteBarrier();   // non-original: keeps the stores around it apart
        nNow = nBuckets;
        ppFirst = ppBuckets;
        ppBucket = &ppFirst[sub_0000000140064860(pName, nLength) & (nNow - 1)];
    }
    else
    {
        ppFirst = ppBuckets;
    }
    return InsertResult_141376DA0(Iterator_141376DA0(pNode, ppBucket, ppFirst + nNow), true);
}
