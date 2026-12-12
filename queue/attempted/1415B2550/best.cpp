// The compiler's atexit destructor of a global array: frees the buffer unless the capacity's top bit marks it as not owned.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_00000001419ED2E8;   // 0x00000001419ED2E8
extern char g_00000001419ED2D8[];   // 0x00000001419ED2D8

// 0x00000001415B2550
void sub_00000001415B2550()
{
    if (g_00000001419ED2E8 & 0x8000000000000000ull)
        return;
    sub_0000000140BB4BD0()->Free(*(void**)g_00000001419ED2D8);
}
