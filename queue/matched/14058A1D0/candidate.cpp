struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Link_14058A1D0
{
    Link_14058A1D0* pNext;                          // 0x00
    Link_14058A1D0** ppPrev;                        // 0x08
};

struct Entry_14058A1D0
{
    unsigned char pad00[0x48];
    Link_14058A1D0* pNext;                          // 0x48
    Link_14058A1D0** ppPrev;                        // 0x50
};

struct Array_14058A1D0
{
    Entry_14058A1D0* pData;                         // 0x00
    long long nCount;                               // 0x08
    long long nCapacity;                            // 0x10 (negative: storage not owned)
};

// Unlinks every entry from its intrusive list, then frees the owned storage.
// 0x000000014058A1D0
void sub_000000014058A1D0(Array_14058A1D0* pThis)
{
    Entry_14058A1D0* pEnd = pThis->pData + pThis->nCount;
    for (Entry_14058A1D0* p = pThis->pData; p != pEnd; ++p)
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
        Entry_14058A1D0* pMemory = pThis->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pThis->pData = 0;
    }
}
