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
extern unsigned long long g_0000000141C34A10;   // 0x0000000141C34A10
struct Key_140CC5830;
extern Key_140CC5830 g_0000000141C34A00;   // 0x0000000141C34A00

// 0x0000000141549260
void sub_0000000141549260()
{
    if (g_0000000141C34A10 & 0x8000000000000000ull)
        return;
    void* pMemory = (*(void**)&g_0000000141C34A00);
    sub_0000000140B3AC60()->Free(pMemory);
}
