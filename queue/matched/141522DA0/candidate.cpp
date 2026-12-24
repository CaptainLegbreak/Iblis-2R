// Ported by tools/clone_port.py from the verified 0x000000014151EF20 (sub_000000014151EF20): the same code once relocations are masked.
// The compiler's atexit destructor of a global array: frees the owned buffer and clears the pointer.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern unsigned long long g_00000001418FC7C8;   // 0x00000001418FC7C8
struct State_14012DB00;
extern State_14012DB00* g_00000001418FC7B8;   // 0x00000001418FC7B8

// 0x0000000141522DA0
void sub_0000000141522DA0()
{
    if (!(g_00000001418FC7C8 & 0x8000000000000000ull))
    {
        void* pMemory = (void*)g_00000001418FC7B8;
        sub_0000000140B3AC60()->Free(pMemory);
        g_00000001418FC7B8 = (State_14012DB00*)nullptr;
    }
}
