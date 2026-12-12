struct IAllocator_15B2870
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_15B2870* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern long long g_00000001419ED508;   // 0x00000001419ED508
extern void* g_00000001419ED4F8;   // 0x00000001419ED4F8

// 0x00000001415B2870
void sub_00000001415B2870()
{
    if (g_00000001419ED508 < 0)
        return;
    void* pMemory = g_00000001419ED4F8;
    sub_0000000140BB4BD0()->Free(pMemory);
}
