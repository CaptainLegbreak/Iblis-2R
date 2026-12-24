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
extern void* g_00000001418FEF28;   // 0x00000001418FEF28
extern long long g_00000001418FEF38;   // 0x00000001418FEF38

// 0x0000000141524240
void sub_0000000141524240()
{
    struct Guard
    {
        ~Guard()
        {
            if (g_00000001418FEF38 >= 0)
            {
                void* pData = g_00000001418FEF28;
                sub_0000000140B3AC60()->Free(pData);
            }
        }
    } tGuard;
}
