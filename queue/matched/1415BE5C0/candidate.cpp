struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern long long g_0000000142093298;   // 0x0000000142093298
extern void* g_0000000142093288;   // 0x0000000142093288

// 0x00000001415BE5C0
void sub_00000001415BE5C0()
{
    if (g_0000000142093298 < 0)
        return;
    void* pMemory = g_0000000142093288;
    sub_0000000140BB4BD0()->Free(pMemory);
    g_0000000142093288 = nullptr;
}
