// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_0000000141E11408;   // 0x0000000141E11408
extern void* g_0000000141E113F8;   // 0x0000000141E113F8

// Destructor of a static container (registered with atexit): frees the buffer it owns and clears the pointer.
// 0x00000001415AD5C0
void sub_00000001415AD5C0()
{
    if (!(g_0000000141E11408 & 0x8000000000000000ull))
    {
        void* pMemory = g_0000000141E113F8;
        sub_0000000140BB4BD0()->Free(pMemory);
        g_0000000141E113F8 = nullptr;
    }
}
