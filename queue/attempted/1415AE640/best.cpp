struct IAllocator_15AE640
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_15AE640* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_00000001419D4B98;   // 0x00000001419D4B98
extern void* g_00000001419D4B88;   // 0x00000001419D4B88

// 0x00000001415AE640
void sub_00000001415AE640()
{
    if (g_00000001419D4B98 & 0x8000000000000000ull)
        return;
    void* pMemory = g_00000001419D4B88;
    sub_0000000140BB4BD0()->Free(pMemory);
}
