// Accessor shape read from the disassembly.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern void* g_0000000142622138;   // 0x0000000142622138
extern unsigned long long g_0000000142622148;   // 0x0000000142622148

// 0x00000001415DB1D0
void sub_00000001415DB1D0()
{
    if (!(g_0000000142622148 & 0x8000000000000000ull))
    {
        void* pMemory = g_0000000142622138;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}
