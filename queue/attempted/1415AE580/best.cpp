struct IAllocator_15AE580
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_15AE580* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern long long g_00000001419D4B38;   // 0x00000001419D4B38
extern void* g_00000001419D4B28;   // 0x00000001419D4B28

// 0x00000001415AE580
void sub_00000001415AE580()
{
    if (g_00000001419D4B38 < 0)
        return;
    void* pMemory = g_00000001419D4B28;
    sub_0000000140BB4BD0()->Free(pMemory);
}
