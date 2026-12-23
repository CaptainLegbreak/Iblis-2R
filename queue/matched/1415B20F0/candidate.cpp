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
extern String_140035890 g_00000001419ED008;   // 0x00000001419ED008
extern long long g_00000001419ED018;   // 0x00000001419ED018

// 0x00000001415B20F0
void sub_00000001415B20F0()
{
    struct Guard
    {
        ~Guard()
        {
            if (*reinterpret_cast<long long*>(&g_00000001419ED018) >= 0)
            {
                void* pData = *reinterpret_cast<void**>(&g_00000001419ED008);
                sub_0000000140BB4BD0()->Free(pData);
            }
        }
    } tGuard;
}
