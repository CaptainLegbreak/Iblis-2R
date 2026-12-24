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
extern void* g_0000000141C34640;   // 0x0000000141C34640
extern long long g_0000000141C34650;   // 0x0000000141C34650

// 0x0000000141548A10
void sub_0000000141548A10()
{
    struct Guard
    {
        ~Guard()
        {
            if (g_0000000141C34650 >= 0)
            {
                void* pData = g_0000000141C34640;
                sub_0000000140B3AC60()->Free(pData);
            }
        }
    } tGuard;
}
