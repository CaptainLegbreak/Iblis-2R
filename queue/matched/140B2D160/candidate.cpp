struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Owned_140B2D160
{
    IAllocator_415AEB00* pAllocator;        // 0x00
    void* pData;                            // 0x08

    void Release() { pAllocator->Free(pData); }
};

// An entry whose allocator pointer carries a "not owned" flag in bit 0.
struct Entry_140B2D160
{
    unsigned long long nAllocator;          // 0x00
    void* pData;                            // 0x08
    char a10[0x10];
};

struct Object_140B2D160
{
    char a00[0x38];
    IAllocator_415AEB00* pEntryAllocator;   // 0x38
    Entry_140B2D160* pEntries;              // 0x40
    unsigned int nEntries;                  // 0x48
    char a4C[0x0C];
    char tContainer[0x58];                  // 0x58
    Owned_140B2D160 tFirst;                 // 0xB0
    char aC0[0x08];
    Owned_140B2D160 tSecond;                // 0xC8
    char aD8[0x08];
    char tBlocks[0x18];                     // 0xE0
};

struct Blocks_140B2DDA0;
struct Container_0000000140B2D210;
void sub_0000000140B2DDA0(Blocks_140B2DDA0* pList);     // 0x0000000140B2DDA0
void sub_0000000140B2D210(Container_0000000140B2D210* pThis);     // 0x0000000140B2D210
void sub_0000000140B2DCA0(Object_140B2D160* pThis);   // 0x0000000140B2DCA0

// Frees the object's members in reverse order, then hands it to the base cleanup.
// 0x0000000140B2D160
void sub_0000000140B2D160(Object_140B2D160* pThis)
{
    sub_0000000140B2DDA0((Blocks_140B2DDA0*)pThis->tBlocks);
    pThis->tSecond.Release();
    pThis->tFirst.Release();
    sub_0000000140B2D210((Container_0000000140B2D210*)pThis->tContainer);
    unsigned int nEntries = pThis->nEntries;
    Entry_140B2D160* pEntry = pThis->pEntries;
    for (unsigned int i = 0; i < nEntries; ++i, ++pEntry)
    {
        if (!(*(unsigned char*)&pEntry->nAllocator & 1))
            ((IAllocator_415AEB00*)(pEntry->nAllocator & ~1ull))->Free(pEntry->pData);
    }
    pThis->pEntryAllocator->Free(pThis->pEntries);
    sub_0000000140B2DCA0(pThis);
}
