// Frees an owned buffer through the allocator unless its capacity marks it as not owned, then clears the pointer.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct OwnedBuffer_140211150
{
    char unk0x00[0x10];
    void* pData;                    // 0x10
    unsigned long long nSize;
    long long nCapacity;            // negative when the buffer is not owned
};

// 0x0000000140211150
void sub_0000000140211150(OwnedBuffer_140211150* pBuffer)
{
    if (pBuffer->nCapacity < 0)
        return;
    void* pMemory = pBuffer->pData;
    sub_0000000140B3AC60()->Free(pMemory);
    pBuffer->pData = nullptr;
}
