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
extern long long g_00000001419ED0D8;   // 0x00000001419ED0D8
extern char g_00000001419ED0C8[];   // 0x00000001419ED0C8

// 0x00000001415B2310
void sub_00000001415B2310()
{
    if (g_00000001419ED0D8 < 0)
        return;
    void* pMemory = *(void**)g_00000001419ED0C8;
    sub_0000000140BB4BD0()->Free(pMemory);
}
