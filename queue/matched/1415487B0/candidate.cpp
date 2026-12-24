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
extern unsigned long long g_0000000141DBBD98;   // 0x0000000141DBBD98
extern void* g_0000000141DBBD88;   // 0x0000000141DBBD88

// 0x00000001415487B0
void sub_00000001415487B0()
{
    if (!(g_0000000141DBBD98 & 0x8000000000000000ull))
    {
        void* pMemory = g_0000000141DBBD88;
        sub_0000000140B3AC60()->Free(pMemory);
        g_0000000141DBBD88 = nullptr;
    }
}
