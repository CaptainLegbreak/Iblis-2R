// Clears and frees a table: marks every bucket empty, frees each group's entries' owned buffers and the group's
// entry array, then frees the bucket, group and third arrays through the table's allocator.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct TaggedBuffer_140B2DFC0
{
    unsigned long long uAllocator;          // 0x00, bit 0 set when not owned
    void* pData;                            // 0x08
};

struct Entry_140B2DCA0
{
    char unk0x00[0x18];
    TaggedBuffer_140B2DFC0 tBuffer;         // 0x18
    char unk0x28[0x10];
};

struct Group_140B2DCA0
{
    char unk0x00[0x18];
    IAllocator_415AEB00* pAllocator;        // 0x18
    Entry_140B2DCA0* pEntries;              // 0x20
    unsigned int nCount;                    // 0x28
};

struct Table_140B2DCA0
{
    unsigned int* pBuckets;                 // 0x00
    Group_140B2DCA0* pGroups;               // 0x08
    void* pExtra;                           // 0x10
    IAllocator_415AEB00* pAllocator;        // 0x18
    unsigned int nBucketCount;              // 0x20
    unsigned int nGroupCount;               // 0x24
};

// 0x0000000140B2DCA0
void sub_0000000140B2DCA0(Table_140B2DCA0* pTable)
{
    if (pTable->pBuckets)
    {
        for (unsigned int i = 0; i < pTable->nBucketCount; ++i)
            pTable->pBuckets[i] = 0xFFFFFFFF;
    }
    for (unsigned int i = 0; i < pTable->nGroupCount; ++i)
    {
        Group_140B2DCA0* pGroup = &pTable->pGroups[i];
        unsigned int nCount = pGroup->nCount;
        Entry_140B2DCA0* pEntry = pGroup->pEntries;
        for (unsigned int j = 0; j < nCount; ++j, ++pEntry)
        {
            if (!(*(unsigned char*)&pEntry->tBuffer.uAllocator & 1))
                reinterpret_cast<IAllocator_415AEB00*>(pEntry->tBuffer.uAllocator & ~1ull)->Free(pEntry->tBuffer.pData);
        }
        pGroup->pAllocator->Free(pGroup->pEntries);
    }
    pTable->nGroupCount = 0;
    pTable->pAllocator->Free(pTable->pBuckets);
    pTable->pAllocator->Free(pTable->pGroups);
    pTable->pAllocator->Free(pTable->pExtra);
}
