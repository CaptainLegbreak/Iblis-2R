struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_405975B0;
void sub_0000000140528C80(Entry_405975B0* pFirst, Entry_405975B0* pLast);   // 0x0000000140528C80
struct Resource_1408AD340
{
    void Release();   // 0x00000001408AD340
};
// iblis: differs the image passes the item in rcx here (as in 0x140528C80 and 0x1404D5A00)

struct Record_14050F4E0;
struct Array_140510BD0;
void sub_0000000140510BD0(Array_140510BD0* pThis, Array_140510BD0* pOther);   // 0x0000000140510BD0

struct Record_14050F4E0
{
    Entry_405975B0* pFirst;              // 0x00 (0xD0-byte entries)
    long long pLast;                     // 0x08
    long long pCapacity;                    // 0x10
    char unk0x18[0x698 - 0x18];
    void* pOwned;                            // 0x698
};

// Move assignment: drops this record's entries and takes over the other's, then
// releases this record's item and takes the other's.
// 0x000000014050F4E0
Record_14050F4E0* sub_000000014050F4E0(Record_14050F4E0* pThis, Record_14050F4E0* pOther)
{
    if (pThis != pOther)
    {
        sub_0000000140528C80(pThis->pFirst, (Entry_405975B0*)((char*)pThis->pFirst + pThis->pLast * 0xD0));
        if (pThis->pCapacity >= 0)
        {
            void* pMemory = pThis->pFirst;
            sub_0000000140B3AC60()->Free(pMemory);
            pThis->pFirst = nullptr;
        }
        sub_0000000140510BD0((Array_140510BD0*)pThis, (Array_140510BD0*)pOther);
    }
    if (pThis->pOwned)
        ((Resource_1408AD340*)(pThis->pOwned))->Release();
    pThis->pOwned = pOther->pOwned;
    pOther->pOwned = nullptr;
    return pThis;
}
