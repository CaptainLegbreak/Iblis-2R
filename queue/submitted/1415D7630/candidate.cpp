struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern bool g_0000000141EAB1D0;   // 0x0000000141EAB1D0
extern long long g_0000000141EAB1B8;   // 0x0000000141EAB1B8
extern void* g_0000000141EAB1A8;   // 0x0000000141EAB1A8

// 0x00000001415D7630
void sub_00000001415D7630()
{
    if (g_0000000141EAB1D0 && g_0000000141EAB1B8 >= 0)
    {
        void* pMemory = g_0000000141EAB1A8;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    g_0000000141EAB1D0 = false;
}
