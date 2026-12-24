struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Item_140ACF3F0
{
    union                                       // 0x00
    {
        unsigned long long nAllocator;          // allocator pointer, tagged in bit 0
        unsigned char nTag;                     // bit 0 set when the data is not owned
    };
    void* pData;                                // 0x08
    char unk0x10[0x10];

    ~Item_140ACF3F0()
    {
        if (!(nTag & 1))
            reinterpret_cast<IAllocator*>(nAllocator & ~1ull)->Free(pData);
    }
};

struct Table_140ACF3F0
{
    IAllocator* pAllocator;                     // 0x00
    Item_140ACF3F0* pItems;                     // 0x08
    unsigned int nItems;                        // 0x10
    char unk0x14[0x1C];

    ~Table_140ACF3F0()
    {
        unsigned int nCount = nItems;
        Item_140ACF3F0* pArray = pItems;
        for (unsigned int i = 0; i < nCount; ++i)
            pArray[i].~Item_140ACF3F0();
        pAllocator->Free(pItems);
    }
};

struct Owner_140ACF3F0
{
    char unk0x00[0x18];
    Table_140ACF3F0 aTables[1];                 // 0x18
};

// Destroys the first nTables tables: each owned item's data, then each table's item array.
// 0x0000000140ACF3F0
void sub_0000000140ACF3F0(Owner_140ACF3F0* pOwner, unsigned int nTables)
{
    for (unsigned int i = 0; i < nTables; ++i)
        pOwner->aTables[i].~Table_140ACF3F0();
}
