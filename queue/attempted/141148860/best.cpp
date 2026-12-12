// Frees the buffer of a container whose capacity word is non-negative (a negative one marks storage it does not
// own), through the allocator.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct OwnedBuffer141148860
{
    char unk0x00[0x10];     // 0x00
    void* pData;            // 0x10
    char unk0x18[0x20 - 0x18];
    long long nCapacity;    // 0x20
};

// 0x0000000141148860
bool sub_0000000141148860(OwnedBuffer141148860* pBuffer)
{
    if (pBuffer->nCapacity < 0)
        return false;
    void* pMemory = pBuffer->pData;
    return sub_0000000140BB4BD0()->Free(pMemory);
}
