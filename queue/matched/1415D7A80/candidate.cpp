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
extern unsigned long long g_0000000141D23C30;   // 0x0000000141D23C30
struct Key_140D495B0;
extern Key_140D495B0 g_0000000141D23C20;   // 0x0000000141D23C20

// 0x00000001415D7A80
void sub_00000001415D7A80()
{
    if (g_0000000141D23C30 & 0x8000000000000000ull)
        return;
    void* pMemory = (*(void**)&g_0000000141D23C20);
    sub_0000000140BB4BD0()->Free(pMemory);
}
