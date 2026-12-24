struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern long long g_0000000141D5F8A0;   // 0x0000000141D5F8A0
extern void* g_0000000141D5F890;   // 0x0000000141D5F890

// 0x000000014152CDF0
void sub_000000014152CDF0()
{
    if (g_0000000141D5F8A0 < 0)
        return;
    void* pMemory = g_0000000141D5F890;
    sub_0000000140B3AC60()->Free(pMemory);
    g_0000000141D5F890 = nullptr;
}
