struct Resource_1409CFF30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Binding_1409CFF30
{
    unsigned long long nKey;          // 0x00
    Resource_1409CFF30* pResource;    // 0x08
    unsigned long long nExtra;        // 0x10
};

struct Table_1409CFF30
{
    unsigned char pad00[0x0C];
    unsigned int nCount;              // 0x0C
    unsigned char pad10[0x20 - 0x10];
    Binding_1409CFF30* pBindings;     // 0x20
};

struct Allocator_1409CFF30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Owner_1409CFF30
{
    unsigned char pad00[0x10];
    Allocator_1409CFF30* pAllocator;  // 0x10
};

// Releases every bound resource in the table, then frees the table.
// 0x00000001409CFF30
void sub_00000001409CFF30(Owner_1409CFF30* pThis, Table_1409CFF30* pTable)
{
    if (!pTable)
        return;
    for (unsigned int i = 0; i < pTable->nCount; ++i)
    {
        Binding_1409CFF30* pBinding = &pTable->pBindings[i];
        if (pBinding->pResource)
        {
            pBinding->pResource->Release();
            pBinding->pResource = nullptr;
        }
    }
    pThis->pAllocator->Free(pTable);
}
