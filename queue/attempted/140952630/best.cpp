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
extern D2Interface14092C060Strc* g_0000000141E36910;   // 0x0000000141E36910
// iblis: differs slot 1 is the allocator's Alloc(size, alignment), as 0x1408D2C50 uses it; other units name it Virtual01

struct Slot_140952630
{
    void (*pfnRelease)(void* pObject);          // 0x00
    void* pObject;                              // 0x08
};

struct Array_140952630
{
    Slot_140952630* pData;                      // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    bool sub_0000000140952630(unsigned long long nWanted, unsigned long long nGrow);
};

// 0x0000000140952630
bool Array_140952630::sub_0000000140952630(unsigned long long nWanted, unsigned long long nGrow)
{
    if (nCapacity >= nWanted)
        return true;
    unsigned long long nNew = nCapacity + nGrow;
    if (nNew < nWanted)
        nNew = nWanted;
    unsigned long long nBytes = nNew * sizeof(Slot_140952630);
    Slot_140952630* pNew = nullptr;
    if (nBytes)
        pNew = (Slot_140952630*)g_0000000141E36910->Alloc(nBytes, 8);
    if (!pNew)
        return false;
    nCapacity = nNew;

    Slot_140952630* pOut = pNew;
    Slot_140952630* pEnd = pData + nCount;
    for (Slot_140952630* p = pData; p != pEnd; ++p, ++pOut)
    {
        pOut->pfnRelease = p->pfnRelease;
        void* pObject = p->pObject;
        p->pObject = nullptr;
        pOut->pObject = pObject;
    }
    pEnd = pData + nCount;
    for (Slot_140952630* p = pData; p != pEnd; ++p)
    {
        if (p->pObject)
            p->pfnRelease(p->pObject);
    }
    if (!bNotOwned)
    {
        D2Interface14092C060Strc* pAllocator = g_0000000141E36910;
        void (**ppTable)(D2Interface14092C060Strc*, void*) = *(void (***)(D2Interface14092C060Strc*, void*))pAllocator;
        ppTable[4](pAllocator, pData);
    }
    pData = pNew;
    bNotOwned = 0;
    return true;
}
