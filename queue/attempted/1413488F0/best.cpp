// Frees the buffer of a container whose capacity word is non-negative (a negative one marks storage it does not
// own), through the allocator.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct OwnedBuffer1413488F0
{
    char unk0x00[0x8];     // 0x00
    void* pData;            // 0x8
    char unk0x10[0x18 - 0x10];
    long long nCapacity;    // 0x18
};

// 0x00000001413488F0
void sub_00000001413488F0(void* pUnused, OwnedBuffer1413488F0* pBuffer)
{
    if (pBuffer->nCapacity < 0)
        return;
    void* pMemory = pBuffer->pData;
    sub_0000000140BB4BD0()->Free(pMemory);
}
