// Written by port/gen3.py from the disassembly.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern unsigned long long g_00000001418FEF90;   // 0x00000001418FEF90
extern void* g_00000001418FEF80;   // 0x00000001418FEF80

// 0x00000001415243C0
void sub_00000001415243C0()
{
    if (g_00000001418FEF90 & 0x8000000000000000ull)
        return;
    void* pMemory = g_00000001418FEF80;
    sub_0000000140B3AC60()->Free(pMemory);
}
