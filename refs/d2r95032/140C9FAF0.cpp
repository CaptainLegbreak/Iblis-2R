struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_140C9FAF0
{
    char pad00[0x10];
    void* pData;          // 0x10
    char pad18[0x8];
    long long nCapacity;  // 0x20, negative when the data is not owned
};

// Frees the owned buffer and clears the pointer.
// 0x0000000140C9FAF0
void sub_0000000140C9FAF0(Buffer_140C9FAF0* pBuffer)
{
    if (pBuffer->nCapacity < 0)
        return;
    void* pData = pBuffer->pData;
    sub_0000000140BB4BD0()->Free(pData);
    pBuffer->pData = 0;
}
