struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern long long g_0000000141D3A180;   // 0x0000000141D3A180
extern void* g_0000000141D3A170;   // 0x0000000141D3A170

// 0x000000014152AFB0
void sub_000000014152AFB0()
{
    if (g_0000000141D3A180 < 0)
        return;
    void* pMemory = g_0000000141D3A170;
    sub_0000000140B3AC60()->Free(pMemory);
    g_0000000141D3A170 = nullptr;
}
