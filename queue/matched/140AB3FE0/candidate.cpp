struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct TaggedBuffer_140AB3FE0
{
    unsigned long long uAllocator;          // 0x00, bit 0 set when not owned
    void* pData;                            // 0x08
};

struct Entry_140AB3FE0
{
    char unk0x00[0x28];
    TaggedBuffer_140AB3FE0 tBuffer;         // 0x28
    char unk0x38[0x10];
};

struct Table_140AB3FE0
{
    IAllocator_415AEB00* pAllocator;        // 0x00
    Entry_140AB3FE0* pEntries;              // 0x08
    unsigned int nCount;                    // 0x10
};

// Frees every entry's owned buffer through its own allocator, then the entry array through the table's allocator.
// 0x0000000140AB3FE0
void sub_0000000140AB3FE0(Table_140AB3FE0* pTable)
{
    unsigned int nCount = pTable->nCount;
    Entry_140AB3FE0* pEntry = pTable->pEntries;
    for (unsigned int i = 0; i < nCount; ++i, ++pEntry)
    {
        if (!(*(unsigned char*)&pEntry->tBuffer.uAllocator & 1))
            reinterpret_cast<IAllocator_415AEB00*>(pEntry->tBuffer.uAllocator & ~1ull)->Free(pEntry->tBuffer.pData);
    }
    pTable->pAllocator->Free(pTable->pEntries);
}
