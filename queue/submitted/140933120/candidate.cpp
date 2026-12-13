// 0x0000000140933120  lane 2r-djd1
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
extern D2Interface14092C060Strc* g_0000000141F25B80;   // 0x0000000141F25B80

struct Slot_140933120
{
    void* p00;                                  // 0x00
    void (*pfnRelease)(void* pObject);          // 0x08
    void* pObject;                              // 0x10
};

struct Array_140933120
{
    Slot_140933120* pData;                      // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x0000000140933120
void sub_0000000140933120(Array_140933120* pArray)
{
    Slot_140933120* pEnd = pArray->pData + pArray->nCount;
    for (Slot_140933120* p = pArray->pData; p != pEnd; ++p)
    {
        if (p->pObject)
            p->pfnRelease(p->pObject);
    }
    if (!pArray->bNotOwned)
    {
        g_0000000141F25B80->Free(pArray->pData);
        pArray->pData = nullptr;
    }
}
