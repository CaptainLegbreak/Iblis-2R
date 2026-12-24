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
extern unsigned long long g_0000000141DCD2F0;   // 0x0000000141DCD2F0
struct String_141186170;
extern String_141186170 g_0000000141DCD2E0;   // 0x0000000141DCD2E0

// 0x000000014154AEF0
void sub_000000014154AEF0()
{
    if (g_0000000141DCD2F0 & 0x8000000000000000ull)
        return;
    void* pMemory = (*(void**)((char*)&g_0000000141DCD2E0));
    sub_0000000140B3AC60()->Free(pMemory);
}
