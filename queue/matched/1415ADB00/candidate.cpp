// The compiler's atexit destructor of a global buffer: frees the storage through the default allocator when
// its capacity is non-negative.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern void* g_00000001419D4628;   // 0x00000001419D4628
extern long long g_00000001419D4638;   // 0x00000001419D4638

// 0x00000001415ADB00
void sub_00000001415ADB00()
{
    struct Guard
    {
        ~Guard()
        {
            if (g_00000001419D4638 >= 0)
            {
                void* pData = g_00000001419D4628;
                sub_0000000140BB4BD0()->Free(pData);
            }
        }
    } tGuard;
}
