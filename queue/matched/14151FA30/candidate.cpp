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
extern void* g_00000001418E58F0;   // 0x00000001418E58F0
extern long long g_00000001418E5900;   // 0x00000001418E5900

// 0x000000014151FA30
void sub_000000014151FA30()
{
    struct Guard
    {
        ~Guard()
        {
            if (g_00000001418E5900 >= 0)
            {
                void* pData = g_00000001418E58F0;
                sub_0000000140B3AC60()->Free(pData);
            }
        }
    } tGuard;
}
