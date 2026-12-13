// Written by port/gen3.py from the disassembly.

struct IAllocator_415D3670
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415D3670* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_0000000141E5A978;   // 0x0000000141E5A978
extern void* g_0000000141E5A968;   // 0x0000000141E5A968

// 0x00000001415D3670
void sub_00000001415D3670()
{
    if (g_0000000141E5A978 & 0x8000000000000000ull)
        return;
    void* pMemory = g_0000000141E5A968;
    sub_0000000140BB4BD0()->Free(pMemory);
}
