struct Resource_140A42C20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Binding_140A42C20
{
    unsigned long long nKey;          // 0x00
    Resource_140A42C20* pResource;    // 0x08
    unsigned long long nExtra;        // 0x10
};

struct Table_140A42C20
{
    unsigned char pad00[0x0C];
    unsigned int nCount;              // 0x0C
    unsigned char pad10[0x20 - 0x10];
    Binding_140A42C20* pBindings;     // 0x20
};

struct Allocator_140A42C20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Owner_140A42C20
{
    unsigned char pad00[0x10];
    Allocator_140A42C20* pAllocator;  // 0x10
};

// Releases every bound resource in the table, then frees the table.
// 0x0000000140A42C20
void sub_0000000140A42C20(Owner_140A42C20* pThis, Table_140A42C20* pTable)
{
    if (!pTable)
        return;
    for (unsigned int i = 0; i < pTable->nCount; ++i)
    {
        Binding_140A42C20* pBinding = &pTable->pBindings[i];
        if (pBinding->pResource)
        {
            pBinding->pResource->Release();
            pBinding->pResource = nullptr;
        }
    }
    pThis->pAllocator->Free(pTable);
}
