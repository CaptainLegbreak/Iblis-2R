// The compiler's atexit destructor of a global array: frees the owned buffer and clears the pointer.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern unsigned long long g_000000014195A460;   // 0x000000014195A460
extern void* g_000000014195A450;   // 0x000000014195A450

// 0x0000000141526EF0
void sub_0000000141526EF0()
{
    if (!(g_000000014195A460 & 0x8000000000000000ull))
    {
        void* pMemory = g_000000014195A450;
        sub_0000000140B3AC60()->Free(pMemory);
        g_000000014195A450 = nullptr;
    }
}
