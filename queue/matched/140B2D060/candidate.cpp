// Releases an object's storage: its entry table at +0x208, the block at +0x1F8 through the allocator at +0x1F0,
// then the owned buffers of its six tagged buffers (last to first).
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

struct Table_140B2DFC0;
void sub_0000000140B2DFC0(Table_140B2DFC0* pTable);   // 0x0000000140B2DFC0

struct Member_140B2D060
{
    TaggedBuffer_140B2DFC0 tBuffer;         // 0x00
    char unk0x10[0x38];
};

struct Object_140B2D060
{
    char unk0x00[0x60];
    Member_140B2D060 aMembers[5];           // 0x60, 0xA8, 0xF0, 0x138, 0x180
    TaggedBuffer_140B2DFC0 tLast;           // 0x1C8
    char unk0x1D8[0x18];
    IAllocator_415AEB00* pAllocator;        // 0x1F0
    void* pBlock;                           // 0x1F8
    char unk0x200[0x08];
    char aTable[0x18];                      // 0x208
};

static __forceinline void FreeTagged_140B2D060(TaggedBuffer_140B2DFC0& tBuffer)
{
    if (!(*(unsigned char*)&tBuffer.uAllocator & 1))
        reinterpret_cast<IAllocator_415AEB00*>(tBuffer.uAllocator & ~1ull)->Free(tBuffer.pData);
}

// 0x0000000140B2D060
void sub_0000000140B2D060(Object_140B2D060* pObject)
{
    sub_0000000140B2DFC0(reinterpret_cast<Table_140B2DFC0*>(pObject->aTable));
    pObject->pAllocator->Free(pObject->pBlock);
    FreeTagged_140B2D060(pObject->tLast);
    FreeTagged_140B2D060(pObject->aMembers[4].tBuffer);
    FreeTagged_140B2D060(pObject->aMembers[3].tBuffer);
    FreeTagged_140B2D060(pObject->aMembers[2].tBuffer);
    FreeTagged_140B2D060(pObject->aMembers[1].tBuffer);
    FreeTagged_140B2D060(pObject->aMembers[0].tBuffer);
}
