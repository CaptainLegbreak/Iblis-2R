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
extern void* g_00000001419ECA58;   // 0x00000001419ECA58
extern long long g_00000001419ECA68;   // 0x00000001419ECA68

// 0x00000001415B1BE0
void sub_00000001415B1BE0()
{
    struct Guard
    {
        ~Guard()
        {
            if (g_00000001419ECA68 >= 0)
            {
                void* pData = g_00000001419ECA58;
                sub_0000000140BB4BD0()->Free(pData);
            }
        }
    } tGuard;
}
