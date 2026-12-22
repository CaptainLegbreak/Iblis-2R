// Makes room in an array of 16-byte callback slots for at least nCount slots, growing by nGrow (or straight to nCount
// when that is more). Slots move by taking their object; the old slots release theirs and the old storage is freed
// unless the array does not own it. Returns false when the allocator fails. Twin of 0x1409C5280 on the default allocator.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Slot_1409C5570
{
    void (*pfnRelease)(void* pObject);          // 0x00
    void* pObject;                              // 0x08
};

struct Array_1409C5570
{
    Slot_1409C5570* pData;                      // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    bool sub_00000001409C5570(unsigned long long nWanted, unsigned long long nGrow);
};

// 0x00000001409C5570
bool Array_1409C5570::sub_00000001409C5570(unsigned long long nWanted, unsigned long long nGrow)
{
    if (nCapacity >= nWanted)
        return true;
    unsigned long long nNew = nCapacity + nGrow;
    if (nNew < nWanted)
        nNew = nWanted;
    Slot_1409C5570* pNew = (Slot_1409C5570*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Slot_1409C5570), 16);
    if (!pNew)
        return false;
    nCapacity = nNew;

    Slot_1409C5570* pOut = pNew;
    Slot_1409C5570* pEnd = pData + nCount;
    for (Slot_1409C5570* p = pData; p != pEnd; ++p, ++pOut)
    {
        pOut->pfnRelease = p->pfnRelease;
        void* pObject = p->pObject;
        p->pObject = nullptr;
        pOut->pObject = pObject;
    }
    pEnd = pData + nCount;
    for (Slot_1409C5570* p = pData; p != pEnd; ++p)
    {
        if (p->pObject)
            p->pfnRelease(p->pObject);
    }
    if (!bNotOwned)
        sub_0000000140BB4BD0()->Free(pData);
    pData = pNew;
    bNotOwned = 0;
    return true;
}
