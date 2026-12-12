// Written by port/gen3.py from the disassembly.

struct IAllocator_415B2B40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415B2B40* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_00000001419EE000;   // 0x00000001419EE000
extern void* g_00000001419EDFF0;   // 0x00000001419EDFF0

// 0x00000001415B2B40
void sub_00000001415B2B40()
{
    if (g_00000001419EE000 & 0x8000000000000000ull)
        return;
    void* pMemory = g_00000001419EDFF0;
    sub_0000000140BB4BD0()->Free(pMemory);
}
