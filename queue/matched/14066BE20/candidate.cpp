struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Object_14066B9A0;
void sub_000000014066B9A0(Object_14066B9A0* pThis);   // 0x000000014066B9A0

struct Entry_14066BE20 { char a[0x28]; };

struct Array_14066BE20
{
    Entry_14066BE20* pEntries;
    unsigned long long nCount;
    long long nCapacity;
};

// 0x000000014066BE20
void sub_000000014066BE20(Array_14066BE20* pThis)
{
    for (Entry_14066BE20* pEntry = pThis->pEntries, *pEnd = pThis->pEntries + pThis->nCount; pEntry != pEnd; ++pEntry)
        sub_000000014066B9A0((Object_14066B9A0*)pEntry);
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pEntries;
        sub_0000000140B3AC60()->Free(pData);
        pThis->pEntries = 0;
    }
}
