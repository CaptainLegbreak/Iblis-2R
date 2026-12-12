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
extern long long g_00000001419E9540;   // 0x00000001419E9540
extern char g_00000001419E9530[];   // 0x00000001419E9530

// 0x00000001415B04E0
void sub_00000001415B04E0()
{
    if (g_00000001419E9540 < 0)
        return;
    void* pMemory = *(void**)g_00000001419E9530;
    sub_0000000140BB4BD0()->Free(pMemory);
}
