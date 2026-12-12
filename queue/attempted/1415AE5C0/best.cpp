struct IAllocator_15AE5C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_15AE5C0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_00000001419D4AB8;   // 0x00000001419D4AB8
extern void* g_00000001419D4AA8;   // 0x00000001419D4AA8

// 0x00000001415AE5C0
void sub_00000001415AE5C0()
{
    if (g_00000001419D4AB8 & 0x8000000000000000ull)
        return;
    void* pMemory = g_00000001419D4AA8;
    sub_0000000140BB4BD0()->Free(pMemory);
}
