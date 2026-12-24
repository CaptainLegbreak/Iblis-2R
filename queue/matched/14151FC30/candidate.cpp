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
extern unsigned long long g_0000000141D22778;   // 0x0000000141D22778
struct Range_00000001400947B0;
extern Range_00000001400947B0* g_0000000141D22768;   // 0x0000000141D22768

// 0x000000014151FC30
void sub_000000014151FC30()
{
    if (!(g_0000000141D22778 & 0x8000000000000000ull))
    {
        void* pMemory = (void*)g_0000000141D22768;
        sub_0000000140B3AC60()->Free(pMemory);
        g_0000000141D22768 = (Range_00000001400947B0*)nullptr;
    }
}
