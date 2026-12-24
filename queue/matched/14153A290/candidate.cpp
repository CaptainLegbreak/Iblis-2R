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
extern unsigned long long g_0000000141D67B38;   // 0x0000000141D67B38
extern char g_0000000141D67B28[];   // 0x0000000141D67B28

// 0x000000014153A290
void sub_000000014153A290()
{
    if (g_0000000141D67B38 & 0x8000000000000000ull)
        return;
    void* pMemory = (*(void**)g_0000000141D67B28);
    sub_0000000140B3AC60()->Free(pMemory);
}
