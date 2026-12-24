struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern bool g_0000000141DBBE38;   // 0x0000000141DBBE38
extern long long g_0000000141DBBE20;   // 0x0000000141DBBE20
extern void* g_0000000141DBBE10;   // 0x0000000141DBBE10

// 0x0000000141548DC0
void sub_0000000141548DC0()
{
    if (g_0000000141DBBE38 && g_0000000141DBBE20 >= 0)
    {
        void* pMemory = g_0000000141DBBE10;
        sub_0000000140B3AC60()->Free(pMemory);
    }
    g_0000000141DBBE38 = false;
}
