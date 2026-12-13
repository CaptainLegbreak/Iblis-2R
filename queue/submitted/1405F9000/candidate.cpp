struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Link_1405F9000
{
    Link_1405F9000* pNext;                          // 0x00
    Link_1405F9000** ppPrev;                        // 0x08
};

struct Entry_1405F9000
{
    unsigned char pad00[0x48];
    Link_1405F9000* pNext;                          // 0x48
    Link_1405F9000** ppPrev;                        // 0x50
};

struct Array_1405F9000
{
    Entry_1405F9000* pData;                         // 0x00
    long long nCount;                               // 0x08
    long long nCapacity;                            // 0x10 (negative: storage not owned)
};

// Unlinks every entry from its intrusive list, then frees the owned storage.
// 0x00000001405F9000
void sub_00000001405F9000(Array_1405F9000* pThis)
{
    Entry_1405F9000* pEnd = pThis->pData + pThis->nCount;
    for (Entry_1405F9000* p = pThis->pData; p != pEnd; ++p)
    {
        if (p->pNext)
        {
            *p->ppPrev = p->pNext;
            p->pNext->ppPrev = p->ppPrev;
        }
        p->ppPrev = 0;
        p->pNext = 0;
    }
    if (pThis->nCapacity >= 0)
    {
        Entry_1405F9000* pMemory = pThis->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pThis->pData = 0;
    }
}
