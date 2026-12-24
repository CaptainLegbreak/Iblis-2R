// 0x00000001408C18B0  lane 2r-djd1
// Destroys an array of 0x18-byte callback slots: calls each slot's release function on its object when one is held,
// then gives the storage back to the allocator unless the array does not own it (the top bit of the capacity word).
struct D2Interface14092C060Strc
{
    virtual void Virtual00();
    virtual int Virtual01(void* pArg, int nValue);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern D2Interface14092C060Strc* g_0000000141E36910;   // 0x0000000141E36910

struct Slot_1408C18B0
{
    void* p00;                                  // 0x00
    void (*pfnRelease)(void* pObject);          // 0x08
    void* pObject;                              // 0x10
};

struct Array_1408C18B0
{
    Slot_1408C18B0* pData;                      // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x00000001408C18B0
void sub_00000001408C18B0(Array_1408C18B0* pArray)
{
    Slot_1408C18B0* pEnd = pArray->pData + pArray->nCount;
    for (Slot_1408C18B0* p = pArray->pData; p != pEnd; ++p)
    {
        if (p->pObject)
            p->pfnRelease(p->pObject);
    }
    if (!pArray->bNotOwned)
    {
        g_0000000141E36910->Free(pArray->pData);
        pArray->pData = nullptr;
    }
}
