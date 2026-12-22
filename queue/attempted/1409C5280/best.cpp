// Makes room in an array of 16-byte callback slots for at least nCount slots, growing by nGrow (or straight to nCount
// when that is more). Slots move by taking their object; the old slots release theirs and the old storage is freed
// unless the array does not own it. Returns false when the allocator fails.
struct D2Interface14092C060Strc
{
    virtual void Virtual00();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern D2Interface14092C060Strc* g_0000000141F25B80;   // 0x0000000141F25B80
// iblis: differs slot 1 is the allocator's Alloc(size, alignment), as 0x140944580 uses it; other units name it Virtual01

struct Slot_1409C5280
{
    void (*pfnRelease)(void* pObject);          // 0x00
    void* pObject;                              // 0x08
};

struct Array_1409C5280
{
    Slot_1409C5280* pData;                      // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    bool sub_00000001409C5280(unsigned long long nWanted, unsigned long long nGrow);
};

// 0x00000001409C5280
bool Array_1409C5280::sub_00000001409C5280(unsigned long long nWanted, unsigned long long nGrow)
{
    if (nCapacity >= nWanted)
        return true;
    unsigned long long nNew = nCapacity + nGrow;
    if (nNew < nWanted)
        nNew = nWanted;
    unsigned long long nBytes = nNew * sizeof(Slot_1409C5280);
    Slot_1409C5280* pNew = nullptr;
    if (nBytes)
        pNew = (Slot_1409C5280*)g_0000000141F25B80->Alloc(nBytes, 8);
    if (!pNew)
        return false;
    nCapacity = nNew;

    Slot_1409C5280* pOut = pNew;
    Slot_1409C5280* pEnd = pData + nCount;
    for (Slot_1409C5280* p = pData; p != pEnd; ++p, ++pOut)
    {
        pOut->pfnRelease = p->pfnRelease;
        void* pObject = p->pObject;
        p->pObject = nullptr;
        pOut->pObject = pObject;
    }
    pEnd = pData + nCount;
    for (Slot_1409C5280* p = pData; p != pEnd; ++p)
    {
        if (p->pObject)
            p->pfnRelease(p->pObject);
    }
    if (!bNotOwned)
    {
        D2Interface14092C060Strc* pAllocator = g_0000000141F25B80;
        void (**ppTable)(D2Interface14092C060Strc*, void*) = *(void (***)(D2Interface14092C060Strc*, void*))pAllocator;
        ppTable[4](pAllocator, pData);
    }
    pData = pNew;
    bNotOwned = 0;
    return true;
}
