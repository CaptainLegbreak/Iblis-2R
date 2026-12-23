// The compiler's atexit destructor of a global buffer: frees the owned memory unless its capacity is marked not owned.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_0000000141EBCB60;   // 0x0000000141EBCB60
struct String_14120A9B0;
extern String_14120A9B0 g_0000000141EBCB50;   // 0x0000000141EBCB50

// 0x00000001415D9D70
void sub_00000001415D9D70()
{
    if (g_0000000141EBCB60 & 0x8000000000000000ull)
        return;
    void* pMemory = (*(void**)((char*)&g_0000000141EBCB50));
    sub_0000000140BB4BD0()->Free(pMemory);
}
