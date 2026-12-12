// 0x0000000141500DF0  frees an owned buffer unless its capacity marks it as not owned

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_0000000141500DF0_Buffer
{
    char pad00[0x28];
    void* pData;            // 0x28
    long long nUnused30;    // 0x30
    long long nCapacity;    // 0x38
};

// 0x0000000141500DF0
void sub_0000000141500DF0(sub_0000000141500DF0_Buffer* pBuffer)
{
    if (pBuffer->nCapacity < 0)
        return;
    void* pData = pBuffer->pData;
    sub_0000000140BB4BD0()->Free(pData);
}
