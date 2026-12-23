// Evicts one entry from the cache (the oldest when none is given): unlinks it, takes its size off the total, lets
// the owner release its key, frees its data, clears it and appends it to the free list.
struct Allocator { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs verified initializer return is unused.
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

struct Node_0000000140CA3D00
{
    void* pData;                            // 0x00
    int nSize;                              // 0x08
    void* pKey;                             // 0x10
    Node_0000000140CA3D00* pNext;          // 0x18
    Node_0000000140CA3D00* pPrev;          // 0x20
};

struct List_0000000140CA3D00
{
    int n00;                                // 0x00
    int nTotalSize;                         // 0x04
    int nCount;                             // 0x08
    char pad0C[0x14];
    Node_0000000140CA3D00* pHead;          // 0x20
    Node_0000000140CA3D00* pTail;          // 0x28
    Node_0000000140CA3D00* pFreeHead;      // 0x30
    Node_0000000140CA3D00* pFreeTail;      // 0x38
    void (*pfnRelease)(Node_0000000140CA3D00* pEntry);    // 0x40
};

void sub_0000000140CA3D00(List_0000000140CA3D00* pCache, Node_0000000140CA3D00* pEntry);   // 0x0000000140CA3D00

// 0x0000000140CA3C20
void sub_0000000140CA3C20(List_0000000140CA3D00* pCache, Node_0000000140CA3D00* pEntry)
{
    if (!pCache->nCount)
        return;
    if (!pEntry)
    {
        pEntry = pCache->pHead;
        if (!pEntry)
            goto Done;
        pCache->pHead = pEntry->pNext;
        if (pCache->pHead)
            pCache->pHead->pPrev = 0;
        else
            pCache->pTail = 0;
        pEntry->pNext = 0;
        pEntry->pPrev = 0;
    }
    else
    {
        sub_0000000140CA3D00(pCache, pEntry);
    }
    pCache->nTotalSize -= pEntry->nSize;
    if (pEntry->pKey)
        pCache->pfnRelease(pEntry);
    if (pEntry->pData)
    {
        sub_00000001407D0100();
        void* pData = pEntry->pData;
        if (pData)
            reinterpret_cast<Allocator*>((char*)&allocator)->Free(pData);
        pEntry->pData = 0;
        pEntry->nSize = 0;
        pEntry->pKey = 0;
    }
    if (!pCache->pFreeTail)
    {
        pCache->pFreeHead = pEntry;
        pCache->pFreeTail = pEntry;
    }
    else
    {
        pCache->pFreeTail->pNext = pEntry;
        pEntry->pPrev = pCache->pFreeTail;
        pCache->pFreeTail = pEntry;
    }
Done:
    pCache->nCount--;
}
