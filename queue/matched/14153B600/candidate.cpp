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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern void* g_0000000141C30D30;   // 0x0000000141C30D30
extern long long g_0000000141C30D40;   // 0x0000000141C30D40

// 0x000000014153B600
void sub_000000014153B600()
{
    struct Guard
    {
        ~Guard()
        {
            if (g_0000000141C30D40 >= 0)
            {
                void* pData = g_0000000141C30D30;
                sub_0000000140B3AC60()->Free(pData);
            }
        }
    } tGuard;
}
