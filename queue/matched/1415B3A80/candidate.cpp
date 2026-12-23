// Written by port/gen3.py from the disassembly.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_00000001419F0978;   // 0x00000001419F0978
extern void* g_00000001419F0968;   // 0x00000001419F0968

// 0x00000001415B3A80
void sub_00000001415B3A80()
{
    if (g_00000001419F0978 & 0x8000000000000000ull)
        return;
    void* pMemory = g_00000001419F0968;
    sub_0000000140BB4BD0()->Free(pMemory);
}
