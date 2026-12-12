struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern long long g_00000001419E9F20;   // 0x00000001419E9F20
extern void* g_00000001419E9F10;   // 0x00000001419E9F10

// 0x00000001415B0BC0
void sub_00000001415B0BC0()
{
    if (g_00000001419E9F20 < 0)
        return;
    void* pMemory = g_00000001419E9F10;
    sub_0000000140BB4BD0()->Free(pMemory);
}
