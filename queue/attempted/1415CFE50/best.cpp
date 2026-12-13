// Written by port/gen3.py from the disassembly.

struct IAllocator_415CFE50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415CFE50* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_0000000141E59668;   // 0x0000000141E59668
extern void* g_0000000141E59658;   // 0x0000000141E59658

// 0x00000001415CFE50
void sub_00000001415CFE50()
{
    if (g_0000000141E59668 & 0x8000000000000000ull)
        return;
    void* pMemory = g_0000000141E59658;
    sub_0000000140BB4BD0()->Free(pMemory);
}
