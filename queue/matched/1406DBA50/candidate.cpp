struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Object_1406DB5D0;
void sub_00000001406DB5D0(Object_1406DB5D0* pThis);   // 0x00000001406DB5D0

struct Entry_1406DBA50 { char a[0x28]; };

struct Array_1406DBA50
{
    Entry_1406DBA50* pEntries;
    unsigned long long nCount;
    long long nCapacity;
};

// 0x00000001406DBA50
void sub_00000001406DBA50(Array_1406DBA50* pThis)
{
    for (Entry_1406DBA50* pEntry = pThis->pEntries, *pEnd = pThis->pEntries + pThis->nCount; pEntry != pEnd; ++pEntry)
        sub_00000001406DB5D0((Object_1406DB5D0*)pEntry);
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pEntries;
        sub_0000000140BB4BD0()->Free(pData);
        pThis->pEntries = 0;
    }
}
