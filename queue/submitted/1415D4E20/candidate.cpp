// Written by port/gen3.py from the disassembly.

struct IAllocator_415D4E20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415D4E20* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_000000014261A5F8;   // 0x000000014261A5F8
extern void* g_000000014261A5E8;   // 0x000000014261A5E8

// 0x00000001415D4E20
void sub_00000001415D4E20()
{
    if (g_000000014261A5F8 & 0x8000000000000000ull)
        return;
    void* pMemory = g_000000014261A5E8;
    sub_0000000140BB4BD0()->Free(pMemory);
}
