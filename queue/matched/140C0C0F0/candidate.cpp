struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Message_1406C2310;
void sub_00000001406C2310(Message_1406C2310* pMessage);   // 0x00000001406C2310

struct Entry_140C0C0F0 { char a[0x40]; };

struct Array_140C0C0F0
{
    Entry_140C0C0F0* pEntries;
    unsigned long long nCount;
    long long nCapacity;
};

// 0x0000000140C0C0F0
void sub_0000000140C0C0F0(Array_140C0C0F0* pThis)
{
    for (Entry_140C0C0F0* pEntry = pThis->pEntries, *pEnd = pThis->pEntries + pThis->nCount; pEntry != pEnd; ++pEntry)
        sub_00000001406C2310((Message_1406C2310*)pEntry);
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pEntries;
        sub_0000000140B3AC60()->Free(pData);
        pThis->pEntries = 0;
    }
}
