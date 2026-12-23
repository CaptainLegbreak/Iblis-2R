struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct OptionalString_14008DFC0;
extern OptionalString_14008DFC0 g_0000000141E15830;   // 0x0000000141E15830
extern long long g_0000000141E15840;   // 0x0000000141E15840
extern bool g_0000000141E15948;   // 0x0000000141E15948

// 0x00000001415B3C90
void sub_00000001415B3C90()
{
    if (g_0000000141E15948 && g_0000000141E15840 >= 0)
    {
        void* pMemory = (*(void**)&g_0000000141E15830);
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    g_0000000141E15948 = false;
}
