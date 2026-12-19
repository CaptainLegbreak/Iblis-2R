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
extern void* g_00000001419ED0F8;   // 0x00000001419ED0F8
extern long long g_00000001419ED108;   // 0x00000001419ED108

// 0x00000001415B2210
void sub_00000001415B2210()
{
    struct Guard
    {
        ~Guard()
        {
            if (g_00000001419ED108 >= 0)
            {
                void* pData = g_00000001419ED0F8;
                sub_0000000140BB4BD0()->Free(pData);
            }
        }
    } tGuard;
}
