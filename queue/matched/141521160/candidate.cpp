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
extern unsigned long long g_0000000141D23070;   // 0x0000000141D23070
struct Entry_1405A1630;
extern Entry_1405A1630** g_0000000141D23060;   // 0x0000000141D23060

// 0x0000000141521160
void sub_0000000141521160()
{
    if (!(g_0000000141D23070 & 0x8000000000000000ull))
    {
        void* pMemory = (void*)g_0000000141D23060;
        sub_0000000140B3AC60()->Free(pMemory);
        g_0000000141D23060 = (Entry_1405A1630**)nullptr;
    }
}
