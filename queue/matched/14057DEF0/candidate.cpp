struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_405975B0;
void sub_00000001405975B0(Entry_405975B0* pFirst, Entry_405975B0* pLast);   // 0x00000001405975B0
struct Resource_14091E930
{
    void Release();   // 0x000000014091E930
};
// iblis: differs the image passes the item in rcx here (as in 0x1405975B0 and 0x1405442A0)

struct Record_14057DEF0;
struct Array_14057F5E0;
void sub_000000014057F5E0(Array_14057F5E0* pThis, Array_14057F5E0* pOther);   // 0x000000014057F5E0

struct Record_14057DEF0
{
    Entry_405975B0* pFirst;              // 0x00 (0xD0-byte entries)
    long long pLast;                     // 0x08
    long long pCapacity;                    // 0x10
    char unk0x18[0x698 - 0x18];
    void* pOwned;                            // 0x698
};

// Move assignment: drops this record's entries and takes over the other's, then
// releases this record's item and takes the other's.
// 0x000000014057DEF0
Record_14057DEF0* sub_000000014057DEF0(Record_14057DEF0* pThis, Record_14057DEF0* pOther)
{
    if (pThis != pOther)
    {
        sub_00000001405975B0(pThis->pFirst, (Entry_405975B0*)((char*)pThis->pFirst + pThis->pLast * 0xD0));
        if (pThis->pCapacity >= 0)
        {
            void* pMemory = pThis->pFirst;
            sub_0000000140BB4BD0()->Free(pMemory);
            pThis->pFirst = nullptr;
        }
        sub_000000014057F5E0((Array_14057F5E0*)pThis, (Array_14057F5E0*)pOther);
    }
    if (pThis->pOwned)
        ((Resource_14091E930*)(pThis->pOwned))->Release();
    pThis->pOwned = pOther->pOwned;
    pOther->pOwned = nullptr;
    return pThis;
}
