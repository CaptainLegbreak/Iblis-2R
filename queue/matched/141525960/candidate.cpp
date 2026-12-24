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
extern unsigned long long g_0000000141906388;   // 0x0000000141906388
struct String_1400357E0;
extern String_1400357E0 g_0000000141906378;   // 0x0000000141906378

// 0x0000000141525960
void sub_0000000141525960()
{
    if (g_0000000141906388 & 0x8000000000000000ull)
        return;
    void* pMemory = (*(void**)&g_0000000141906378);
    sub_0000000140B3AC60()->Free(pMemory);
}
