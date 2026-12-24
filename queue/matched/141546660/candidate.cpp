// The compiler's atexit destructor of a global buffer: frees the owned memory unless its capacity is marked not owned.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern unsigned long long g_000000014252AA68;   // 0x000000014252AA68
extern void* g_000000014252AA58;   // 0x000000014252AA58

// 0x0000000141546660
void sub_0000000141546660()
{
    if (g_000000014252AA68 & 0x8000000000000000ull)
        return;
    void* pMemory = g_000000014252AA58;
    sub_0000000140B3AC60()->Free(pMemory);
}
