// 0x0000000141377480  frees an owned buffer unless its capacity marks it as not owned

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_0000000141377480_Buffer
{
    long long nUnused00;    // 0x00
    void* pData;            // 0x08
    long long nUnused10;    // 0x10
    long long nCapacity;    // 0x18
};

// 0x0000000141377480
void sub_0000000141377480(void* pUnused, sub_0000000141377480_Buffer* pBuffer)
{
    if (pBuffer->nCapacity < 0)
        return;
    void* pData = pBuffer->pData;
    sub_0000000140BB4BD0()->Free(pData);
}
