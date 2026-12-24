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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Allocator_1412E8130;
typedef void* (*AllocFn_1412E8130)(Allocator_1412E8130* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1412E8130
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1412E8130 pfnAlloc;             // 0x08
};
struct Allocator_1412E8130
{
    AllocatorVtbl_1412E8130* pVtbl;         // 0x00
};

#include <new>
struct String_140C2E2D0
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
};
unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960
struct Node_140C2E2D0;
// The first argument is never read (LTCG drops its setup), so what the original passed there is not known.
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60
struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pMap, unsigned long long nRequested);   // 0x0000000140077F70

struct Value_1412E8130
{
    int n0x00;                                  // 0x00
    int n0x04;                                  // 0x04
    int n0x08;                                  // 0x08
    String_000000014005D040 s0x10;              // 0x10
    unsigned long long n0x38;                   // 0x38
    unsigned long long n0x40;                   // 0x40
    unsigned long long n0x48;                   // 0x48
    int n0x50;                                  // 0x50
    String_000000014005D040 s0x58;              // 0x58
    bool b0x80;                                 // 0x80
};
struct Entry_1412E8130
{
    String_000000014005D040 sName;              // 0x00
    Value_1412E8130 tValue;                     // 0x28
};
struct Node_1412E8130
{
    Node_1412E8130* pNext;                      // 0x00
    Entry_1412E8130 tEntry;                     // 0x08
};
struct Iterator_1412E8130
{
    Node_1412E8130* pNode;                      // 0x00
    Node_1412E8130** ppBucket;                  // 0x08
    Node_1412E8130** ppEnd;                     // 0x10

    Iterator_1412E8130(Node_1412E8130* pN, Node_1412E8130** ppB, Node_1412E8130** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
};
struct InsertResult_1412E8130
{
    Iterator_1412E8130 tIt;                     // 0x00
    bool bInserted;                             // 0x18

    InsertResult_1412E8130(const Iterator_1412E8130& it, bool b) : tIt(it), bInserted(b) {}
};
// A chained hash map with a power-of-two bucket count.
struct Map_1412E8130
{
    unsigned long long nBuckets;                // 0x00
    Node_1412E8130** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18

    InsertResult_1412E8130 Insert(Entry_1412E8130&& tEntry);
};

// Moves an entry into the map when its name isn't there: the iterator is where the name is, the flag whether it was new.
// 0x00000001412E8130
InsertResult_1412E8130 Map_1412E8130::Insert(Entry_1412E8130&& tEntry)
{
    Node_1412E8130** ppFirst = ppBuckets;
    if (!ppFirst)
    {
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(this), nBuckets);
        ppFirst = ppBuckets;
    }
    const unsigned long long nCount = nBuckets;
    const unsigned long long nBucket = sub_000000014005F960(tEntry.sName.pData, tEntry.sName.nSize) & (nCount - 1);
    Node_1412E8130** ppBucket = &ppFirst[nBucket];
    Node_1412E8130** ppSlot = reinterpret_cast<Node_1412E8130**>(sub_0000000140064A60(0, reinterpret_cast<Node_140C2E2D0**>(ppBucket), reinterpret_cast<const String_140C2E2D0*>(&tEntry.sName)));
    if (*ppSlot)
        return InsertResult_1412E8130(Iterator_1412E8130(*ppSlot, ppBucket, ppFirst + nCount), false);
    Allocator_1412E8130* pAllocator = (Allocator_1412E8130*)sub_0000000140B3AC60();
    AllocFn_1412E8130 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_1412E8130* pNode = (Node_1412E8130*)pfnAlloc(pAllocator, sizeof(Node_1412E8130), 0x10);
    pNode->pNext = nullptr;
    ::new (static_cast<void*>(&pNode->tEntry)) Entry_1412E8130(static_cast<Entry_1412E8130&&>(tEntry));
    *ppSlot = pNode;
    ++nSize;
    unsigned long long nNow = nBuckets;
    if (static_cast<float>(nSize) / static_cast<float>(nNow) > fMaxLoadFactor)
    {
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(this), nNow * 2);
        const unsigned long long nLength = tEntry.sName.nSize;
        const char* pName = tEntry.sName.pData;
        _ReadWriteBarrier();   // non-original: keeps the stores around it apart
        nNow = nBuckets;
        ppFirst = ppBuckets;
        ppBucket = &ppFirst[sub_000000014005F960(pName, nLength) & (nNow - 1)];
    }
    else
    {
        ppFirst = ppBuckets;
    }
    return InsertResult_1412E8130(Iterator_1412E8130(pNode, ppBucket, ppFirst + nNow), true);
}
