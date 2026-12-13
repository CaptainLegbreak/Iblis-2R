// Written by port/gen3.py from the disassembly.

struct IAllocator_415D0030
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415D0030* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_0000000141E59690;   // 0x0000000141E59690
extern void* g_0000000141E59680;   // 0x0000000141E59680

// 0x00000001415D0030
void sub_00000001415D0030()
{
    if (g_0000000141E59690 & 0x8000000000000000ull)
        return;
    void* pMemory = g_0000000141E59680;
    sub_0000000140BB4BD0()->Free(pMemory);
}
