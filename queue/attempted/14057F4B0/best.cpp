// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A 20-byte entry, copied as it is.
struct Entry_14057F4B0
{
    unsigned int aValues[5];
};

// An array: 63-bit capacity, top bit set while the storage is not the array's own (fixed storage it may not free).
struct Array_14057F4B0
{
    Entry_14057F4B0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    // Copies [pFirst, pLast) in, reallocating when it does not fit or the storage is not fixed.
    void Assign(const Entry_14057F4B0* pFirst, const Entry_14057F4B0* pLast)
    {
        unsigned long long nCount = pLast - pFirst;
        if (nCount > nCapacity || !bNotOwned)
        {
            pData = (Entry_14057F4B0*)sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Entry_14057F4B0), 16);
            bNotOwned = 0;
            nCapacity = nCount;
        }
        Entry_14057F4B0* pTo = pData;
        for (; pFirst != pLast; ++pFirst, ++pTo)
            *pTo = *pFirst;
        nSize = nCount;
    }
};

// Move assignment: takes the other array's storage when it owns it, else copies its entries.
// 0x000000014057F4B0
void sub_000000014057F4B0(Array_14057F4B0* pThis, Array_14057F4B0* pOther)
{
    if (!pOther->bNotOwned)
    {
        Entry_14057F4B0* pData = pOther->pData;
        pThis->bNotOwned = 0;
        pThis->pData = pData;
        pThis->nSize = pOther->nSize;
        pThis->nCapacity = pOther->nCapacity;
        pOther->pData = nullptr;
        pOther->nSize = 0;
        pOther->nCapacity = 0;
    }
    else
    {
        pThis->nSize = 0;
        pThis->Assign(pOther->pData, pOther->pData + pOther->nSize);
    }
}
