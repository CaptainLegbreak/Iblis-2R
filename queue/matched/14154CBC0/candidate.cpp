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
struct String_1400357E0;
extern String_1400357E0 g_0000000141C38308;   // 0x0000000141C38308
extern long long g_0000000141C38318;   // 0x0000000141C38318

// 0x000000014154CBC0
void sub_000000014154CBC0()
{
    struct Guard
    {
        ~Guard()
        {
            if (*reinterpret_cast<long long*>(&g_0000000141C38318) >= 0)
            {
                void* pData = *reinterpret_cast<void**>(&g_0000000141C38308);
                sub_0000000140B3AC60()->Free(pData);
            }
        }
    } tGuard;
}
