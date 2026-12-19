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
extern void* g_0000000141D20C80;   // 0x0000000141D20C80
extern long long g_0000000141D20C90;   // 0x0000000141D20C90

// 0x00000001415CD950
void sub_00000001415CD950()
{
    struct Guard
    {
        ~Guard()
        {
            if (g_0000000141D20C90 >= 0)
            {
                void* pData = g_0000000141D20C80;
                sub_0000000140BB4BD0()->Free(pData);
            }
        }
    } tGuard;
}
