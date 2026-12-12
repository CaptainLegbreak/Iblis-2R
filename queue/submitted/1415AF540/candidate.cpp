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
extern unsigned long long g_00000001419D6570;   // 0x00000001419D6570
extern void* g_00000001419D6560;   // 0x00000001419D6560

// 0x00000001415AF540
void sub_00000001415AF540()
{
    if (!(g_00000001419D6570 & 0x8000000000000000ull))
    {
        void* pMemory = g_00000001419D6560;
        sub_0000000140BB4BD0()->Free(pMemory);
        g_00000001419D6560 = nullptr;
    }
}
