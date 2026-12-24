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
extern void* g_0000000141C2D958;   // 0x0000000141C2D958
extern long long g_0000000141C2D968;   // 0x0000000141C2D968

// 0x0000000141530140
void sub_0000000141530140()
{
    struct Guard
    {
        ~Guard()
        {
            if (g_0000000141C2D968 >= 0)
            {
                void* pData = g_0000000141C2D958;
                sub_0000000140B3AC60()->Free(pData);
            }
        }
    } tGuard;
}
