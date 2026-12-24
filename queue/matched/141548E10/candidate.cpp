struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern bool g_0000000141DBBDF8;   // 0x0000000141DBBDF8
extern long long g_0000000141DBBDE0;   // 0x0000000141DBBDE0
extern void* g_0000000141DBBDD0;   // 0x0000000141DBBDD0

// 0x0000000141548E10
void sub_0000000141548E10()
{
    if (g_0000000141DBBDF8 && g_0000000141DBBDE0 >= 0)
    {
        void* pMemory = g_0000000141DBBDD0;
        sub_0000000140B3AC60()->Free(pMemory);
    }
    g_0000000141DBBDF8 = false;
}
