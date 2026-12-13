// Written by port/gen3.py from the disassembly.

struct IAllocator_415CF560
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415CF560* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_0000000141E59280;   // 0x0000000141E59280
extern void* g_0000000141E59270;   // 0x0000000141E59270

// 0x00000001415CF560
void sub_00000001415CF560()
{
    if (g_0000000141E59280 & 0x8000000000000000ull)
        return;
    void* pMemory = g_0000000141E59270;
    sub_0000000140BB4BD0()->Free(pMemory);
}
