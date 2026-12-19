// Ported by tools/clone_port.py from the verified 0x00000001415AD610 (sub_00000001415AD610): the same code once relocations are masked.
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
extern unsigned long long g_00000001419EB838;   // 0x00000001419EB838
extern void* g_00000001419EB828;   // 0x00000001419EB828
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// 0x00000001415B1520
void sub_00000001415B1520()
{
    if (!(g_00000001419EB838 & 0x8000000000000000ull))
    {
        void* pMemory = g_00000001419EB828;
        sub_0000000140BB4BD0()->Free(pMemory);
        g_00000001419EB828 = nullptr;
    }
}
