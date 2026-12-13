struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern long long g_0000000142093338;   // 0x0000000142093338
extern void* g_0000000142093328;   // 0x0000000142093328

// 0x00000001415BE4D0
void sub_00000001415BE4D0()
{
    if (g_0000000142093338 < 0)
        return;
    void* pMemory = g_0000000142093328;
    sub_0000000140BB4BD0()->Free(pMemory);
    g_0000000142093328 = nullptr;
}
