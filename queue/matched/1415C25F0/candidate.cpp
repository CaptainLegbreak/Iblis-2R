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
struct String_140035890;
extern String_140035890 g_0000000141D1D950;   // 0x0000000141D1D950
extern long long g_0000000141D1D960;   // 0x0000000141D1D960

// 0x00000001415C25F0
void sub_00000001415C25F0()
{
    struct Guard
    {
        ~Guard()
        {
            if (*reinterpret_cast<long long*>(&g_0000000141D1D960) >= 0)
            {
                void* pData = *reinterpret_cast<void**>(&g_0000000141D1D950);
                sub_0000000140BB4BD0()->Free(pData);
            }
        }
    } tGuard;
}
