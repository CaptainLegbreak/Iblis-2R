struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_140532080
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
    char pad18[0x60 - 0x18];
};

struct Owner_140532080
{
    char pad00[0x38];
    Entry_140532080* pBegin;                // 0x38
    Entry_140532080* pEnd;                  // 0x40
};

// Frees the owned storage of every entry, then empties the array.
// 0x0000000140532080
void sub_0000000140532080(Owner_140532080* pThis)
{
    Entry_140532080* pEnd = pThis->pEnd;
    for (Entry_140532080* pEntry = pThis->pBegin; pEntry != pEnd; ++pEntry)
    {
        if (pEntry->nHandle >= 0)
        {
            void* pMemory = pEntry->pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    pThis->pEnd = pThis->pBegin;
}
