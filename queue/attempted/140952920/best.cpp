// Makes room in an array of 16-byte callback slots for at least nCount slots, growing by nGrow (or straight to nCount
// when that is more). Slots move by taking their object; the old slots release theirs and the old storage is freed
// unless the array does not own it. Returns false when the allocator fails. Twin of 0x140952630 on the default allocator.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Slot_140952920
{
    void (*pfnRelease)(void* pObject);          // 0x00
    void* pObject;                              // 0x08
};

struct Array_140952920
{
    Slot_140952920* pData;                      // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    bool sub_0000000140952920(unsigned long long nWanted, unsigned long long nGrow);
};

// 0x0000000140952920
bool Array_140952920::sub_0000000140952920(unsigned long long nWanted, unsigned long long nGrow)
{
    if (nCapacity >= nWanted)
        return true;
    unsigned long long nNew = nCapacity + nGrow;
    if (nNew < nWanted)
        nNew = nWanted;
    Slot_140952920* pNew = (Slot_140952920*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Slot_140952920), 16);
    if (!pNew)
        return false;
    nCapacity = nNew;

    Slot_140952920* pOut = pNew;
    Slot_140952920* pEnd = pData + nCount;
    for (Slot_140952920* p = pData; p != pEnd; ++p, ++pOut)
    {
        pOut->pfnRelease = p->pfnRelease;
        void* pObject = p->pObject;
        p->pObject = nullptr;
        pOut->pObject = pObject;
    }
    pEnd = pData + nCount;
    for (Slot_140952920* p = pData; p != pEnd; ++p)
    {
        if (p->pObject)
            p->pfnRelease(p->pObject);
    }
    if (!bNotOwned)
        sub_0000000140B3AC60()->Free(pData);
    pData = pNew;
    bNotOwned = 0;
    return true;
}
