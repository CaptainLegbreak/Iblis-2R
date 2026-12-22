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
struct Allocator_140CAA0F0;
typedef void* (*AllocFn_140CAA0F0)(Allocator_140CAA0F0* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_140CAA0F0
{
    void* pfnSlot0;                         // 0x00
    AllocFn_140CAA0F0 pfnAlloc;             // 0x08
};
struct Allocator_140CAA0F0
{
    AllocatorVtbl_140CAA0F0* pVtbl;         // 0x00
};

#include <new>
struct String_140CA9E50
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
struct String_1407B9370
{
    String_140CA9E50 tText;                     // 0x00
    char unk0x10[0x40];

    String_1407B9370(String_1407B9370&& other);   // 0x00000001407B9370
};
unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860
struct Node_140CA9E50;
// The first argument is never read (LTCG drops its setup), so what the original passed there is not known.
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0
struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pMap, unsigned long long nRequested);   // 0x0000000140086D30

struct Entry_140CAA0F0
{
    String_1407B9370 sName;                     // 0x00
    int nValue;                                 // 0x50
};
struct Node_140CAA0F0
{
    Node_140CAA0F0* pNext;                      // 0x00
    Entry_140CAA0F0 tEntry;                     // 0x08
};
struct Iterator_140CAA0F0
{
    Node_140CAA0F0* pNode;                      // 0x00
    Node_140CAA0F0** ppBucket;                  // 0x08
    Node_140CAA0F0** ppEnd;                     // 0x10

    Iterator_140CAA0F0(Node_140CAA0F0* pN, Node_140CAA0F0** ppB, Node_140CAA0F0** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
};
struct InsertResult_140CAA0F0
{
    Iterator_140CAA0F0 tIt;                     // 0x00
    bool bInserted;                             // 0x18

    InsertResult_140CAA0F0(const Iterator_140CAA0F0& it, bool b) : tIt(it), bInserted(b) {}
};
// A chained hash map with a power-of-two bucket count.
struct Map_140CAA0F0
{
    unsigned long long nBuckets;                // 0x00
    Node_140CAA0F0** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18

    InsertResult_140CAA0F0 Insert(Entry_140CAA0F0&& tEntry);
};

// Moves an entry into the map when its name isn't there: the iterator is where the name is, the flag whether it was new.
// 0x0000000140CAA0F0
InsertResult_140CAA0F0 Map_140CAA0F0::Insert(Entry_140CAA0F0&& tEntry)
{
    Node_140CAA0F0** ppFirst = ppBuckets;
    if (!ppFirst)
    {
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBuckets);
        ppFirst = ppBuckets;
    }
    const unsigned long long nCount = nBuckets;
    const unsigned long long nBucket = sub_0000000140064860(tEntry.sName.tText.pData, tEntry.sName.tText.nSize) & (nCount - 1);
    Node_140CAA0F0** ppBucket = &ppFirst[nBucket];
    Node_140CAA0F0** ppSlot = reinterpret_cast<Node_140CAA0F0**>(sub_0000000140069FB0(0, reinterpret_cast<Node_140CA9E50**>(ppBucket), &tEntry.sName.tText));
    if (*ppSlot)
        return InsertResult_140CAA0F0(Iterator_140CAA0F0(*ppSlot, ppBucket, ppFirst + nCount), false);
    Allocator_140CAA0F0* pAllocator = (Allocator_140CAA0F0*)sub_0000000140BB4BD0();
    AllocFn_140CAA0F0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_140CAA0F0* pNode = (Node_140CAA0F0*)pfnAlloc(pAllocator, sizeof(Node_140CAA0F0), 0x10);
    pNode->pNext = nullptr;
    ::new (static_cast<void*>(&pNode->tEntry)) Entry_140CAA0F0(static_cast<Entry_140CAA0F0&&>(tEntry));
    *ppSlot = pNode;
    ++nSize;
    unsigned long long nNow = nBuckets;
    if (static_cast<float>(nSize) / static_cast<float>(nNow) > fMaxLoadFactor)
    {
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nNow * 2);
        const unsigned long long nLength = tEntry.sName.tText.nSize;
        const char* pName = tEntry.sName.tText.pData;
        _ReadWriteBarrier();   // non-original: keeps the stores around it apart
        nNow = nBuckets;
        ppFirst = ppBuckets;
        ppBucket = &ppFirst[sub_0000000140064860(pName, nLength) & (nNow - 1)];
    }
    else
    {
        ppFirst = ppBuckets;
    }
    return InsertResult_140CAA0F0(Iterator_140CAA0F0(pNode, ppBucket, ppFirst + nNow), true);
}
