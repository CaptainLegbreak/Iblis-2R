// Written by port/gen3.py from the disassembly.

struct IAllocator_415C2E30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415C2E30* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_0000000141E55180;   // 0x0000000141E55180
extern void* g_0000000141E55170;   // 0x0000000141E55170

// 0x00000001415C2E30
void sub_00000001415C2E30()
{
    if (g_0000000141E55180 & 0x8000000000000000ull)
        return;
    void* pMemory = g_0000000141E55170;
    sub_0000000140BB4BD0()->Free(pMemory);
}
