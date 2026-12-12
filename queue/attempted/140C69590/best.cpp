struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_140C69590
{
    void* pVtbl;              // 0x00
    void* pMemory;            // 0x08
    long long nSize;          // 0x10
    int nPad; int nCapacity;     // 0x18 (negative: not owned)
};

// 0x0000000140C69590
void sub_0000000140C69590(Buffer_140C69590* pBuffer)
{
    if (pBuffer->nCapacity < 0)
        return;
    void* pMemory = pBuffer->pMemory;
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    pAllocator->Free(pMemory);
}
