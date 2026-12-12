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
extern long long g_00000001419EDF48;   // 0x00000001419EDF48
extern void* g_00000001419EDF38;   // 0x00000001419EDF38

// 0x00000001415B2B00
void sub_00000001415B2B00()
{
    if (g_00000001419EDF48 < 0)
        return;
    void* pMemory = g_00000001419EDF38;
    return sub_0000000140BB4BD0()->Free(pMemory);
}
