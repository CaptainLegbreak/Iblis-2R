struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern long long g_00000001420932E8;   // 0x00000001420932E8
extern void* g_00000001420932D8;   // 0x00000001420932D8

// 0x00000001415BE570
void sub_00000001415BE570()
{
    if (g_00000001420932E8 < 0)
        return;
    void* pMemory = g_00000001420932D8;
    sub_0000000140BB4BD0()->Free(pMemory);
    g_00000001420932D8 = nullptr;
}
