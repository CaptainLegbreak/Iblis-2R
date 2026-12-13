// At exit: frees the global inline string's heap storage through the default allocator, unless it is inline.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern char* g_0000000141D27578;       // 0x0000000141D27578
extern long long g_0000000141D27588;   // 0x0000000141D27588

// 0x00000001415DB550
void sub_00000001415DB550()
{
    if (g_0000000141D27588 >= 0)
    {
        char* pData = g_0000000141D27578;
        sub_0000000140BB4BD0()->Free(pData);
    }
}
