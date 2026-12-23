// The compiler's atexit destructor of a global array: frees the owned buffer and clears the pointer.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_0000000141E157E8;   // 0x0000000141E157E8
extern void** g_0000000141E157D8;   // 0x0000000141E157D8

// 0x00000001415B3BA0
void sub_00000001415B3BA0()
{
    if (!(g_0000000141E157E8 & 0x8000000000000000ull))
    {
        void* pMemory = (void*)g_0000000141E157D8;
        sub_0000000140BB4BD0()->Free(pMemory);
        g_0000000141E157D8 = (void**)nullptr;
    }
}
