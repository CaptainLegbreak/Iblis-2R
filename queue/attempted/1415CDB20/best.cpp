// Written by port/gen3.py from the disassembly.

struct IAllocator_415CDB20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415CDB20* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_0000000141E58998;   // 0x0000000141E58998
extern void* g_0000000141E58988;   // 0x0000000141E58988

// 0x00000001415CDB20
void sub_00000001415CDB20()
{
    if (g_0000000141E58998 & 0x8000000000000000ull)
        return;
    void* pMemory = g_0000000141E58988;
    sub_0000000140BB4BD0()->Free(pMemory);
}
