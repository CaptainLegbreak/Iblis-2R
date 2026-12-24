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
struct Allocator_140C2E500;
typedef void* (*AllocFn_140C2E500)(Allocator_140C2E500* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_140C2E500
{
    void* pfnSlot0;                         // 0x00
    AllocFn_140C2E500 pfnAlloc;             // 0x08
};
struct Allocator_140C2E500
{
    AllocatorVtbl_140C2E500* pVtbl;         // 0x00
};

#include <new>
struct String_140C2E2D0
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
struct String_1407496C0
{
    String_140C2E2D0 tText;                     // 0x00
    char unk0x10[0x40];

    String_1407496C0(String_1407496C0&& other);   // 0x00000001407496C0
};
unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960
struct Node_140C2E2D0;
// The first argument is never read (LTCG drops its setup), so what the original passed there is not known.
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60
struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pMap, unsigned long long nRequested);   // 0x0000000140077F70

struct Entry_140C2E500
{
    String_1407496C0 sName;                     // 0x00
    int nValue;                                 // 0x50
};
struct Node_140C2E500
{
    Node_140C2E500* pNext;                      // 0x00
    Entry_140C2E500 tEntry;                     // 0x08
};
struct Iterator_140C2E500
{
    Node_140C2E500* pNode;                      // 0x00
    Node_140C2E500** ppBucket;                  // 0x08
    Node_140C2E500** ppEnd;                     // 0x10

    Iterator_140C2E500(Node_140C2E500* pN, Node_140C2E500** ppB, Node_140C2E500** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
};
struct InsertResult_140C2E500
{
    Iterator_140C2E500 tIt;                     // 0x00
    bool bInserted;                             // 0x18

    InsertResult_140C2E500(const Iterator_140C2E500& it, bool b) : tIt(it), bInserted(b) {}
};
// A chained hash map with a power-of-two bucket count.
struct Map_140C2E500
{
    unsigned long long nBuckets;                // 0x00
    Node_140C2E500** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18

    InsertResult_140C2E500 Insert(Entry_140C2E500&& tEntry);
};

// Moves an entry into the map when its name isn't there: the iterator is where the name is, the flag whether it was new.
// 0x0000000140C2E500
InsertResult_140C2E500 Map_140C2E500::Insert(Entry_140C2E500&& tEntry)
{
    Node_140C2E500** ppFirst = ppBuckets;
    if (!ppFirst)
    {
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(this), nBuckets);
        ppFirst = ppBuckets;
    }
    const unsigned long long nCount = nBuckets;
    const unsigned long long nBucket = sub_000000014005F960(tEntry.sName.tText.pData, tEntry.sName.tText.nSize) & (nCount - 1);
    Node_140C2E500** ppBucket = &ppFirst[nBucket];
    Node_140C2E500** ppSlot = reinterpret_cast<Node_140C2E500**>(sub_0000000140064A60(0, reinterpret_cast<Node_140C2E2D0**>(ppBucket), &tEntry.sName.tText));
    if (*ppSlot)
        return InsertResult_140C2E500(Iterator_140C2E500(*ppSlot, ppBucket, ppFirst + nCount), false);
    Allocator_140C2E500* pAllocator = (Allocator_140C2E500*)sub_0000000140B3AC60();
    AllocFn_140C2E500 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_140C2E500* pNode = (Node_140C2E500*)pfnAlloc(pAllocator, sizeof(Node_140C2E500), 0x10);
    pNode->pNext = nullptr;
    ::new (static_cast<void*>(&pNode->tEntry)) Entry_140C2E500(static_cast<Entry_140C2E500&&>(tEntry));
    *ppSlot = pNode;
    ++nSize;
    unsigned long long nNow = nBuckets;
    if (static_cast<float>(nSize) / static_cast<float>(nNow) > fMaxLoadFactor)
    {
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(this), nNow * 2);
        const unsigned long long nLength = tEntry.sName.tText.nSize;
        const char* pName = tEntry.sName.tText.pData;
        _ReadWriteBarrier();   // non-original: keeps the stores around it apart
        nNow = nBuckets;
        ppFirst = ppBuckets;
        ppBucket = &ppFirst[sub_000000014005F960(pName, nLength) & (nNow - 1)];
    }
    else
    {
        ppFirst = ppBuckets;
    }
    return InsertResult_140C2E500(Iterator_140C2E500(pNode, ppBucket, ppFirst + nNow), true);
}
