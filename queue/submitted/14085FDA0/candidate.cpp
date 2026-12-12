struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

// 0x000000014085FDA0
void sub_000000014085FDA0(void* pUnused1, void* pUnused2, void* pMemory)
{
    if (pMemory)
        sub_0000000140BB4BD0()->Free(pMemory);
}
