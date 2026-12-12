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
extern long long g_00000001419E9B70;   // 0x00000001419E9B70
extern char g_00000001419E9B60[];   // 0x00000001419E9B60

// 0x00000001415B04A0
void sub_00000001415B04A0()
{
    if (g_00000001419E9B70 < 0)
        return;
    void* pMemory = *(void**)g_00000001419E9B60;
    sub_0000000140BB4BD0()->Free(pMemory);
}
