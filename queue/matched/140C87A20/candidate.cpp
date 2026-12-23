struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Message_140732010;
void sub_0000000140732010(Message_140732010* pMessage);   // 0x0000000140732010

struct Entry_140C87A20 { char a[0x40]; };

struct Array_140C87A20
{
    Entry_140C87A20* pEntries;
    unsigned long long nCount;
    long long nCapacity;
};

// 0x0000000140C87A20
void sub_0000000140C87A20(Array_140C87A20* pThis)
{
    for (Entry_140C87A20* pEntry = pThis->pEntries, *pEnd = pThis->pEntries + pThis->nCount; pEntry != pEnd; ++pEntry)
        sub_0000000140732010((Message_140732010*)pEntry);
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pEntries;
        sub_0000000140BB4BD0()->Free(pData);
        pThis->pEntries = 0;
    }
}
