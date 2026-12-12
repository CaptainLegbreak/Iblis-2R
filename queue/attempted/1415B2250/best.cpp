// Frees a global buffer through the allocator unless its capacity marks it as not owned.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern long long g_00000001419ED078;   // 0x00000001419ED078
extern void* g_00000001419ED068;   // 0x00000001419ED068

// 0x00000001415B2250
void sub_00000001415B2250()
{
    if (g_00000001419ED078 < 0)
        return;
    void* pMemory = g_00000001419ED068;
    return sub_0000000140BB4BD0()->Free(pMemory);
}
