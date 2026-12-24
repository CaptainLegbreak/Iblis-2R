struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern long long g_0000000141FA3D20;   // 0x0000000141FA3D20
extern void* g_0000000141FA3D10;   // 0x0000000141FA3D10

// 0x000000014152FD30
void sub_000000014152FD30()
{
    if (g_0000000141FA3D20 < 0)
        return;
    void* pMemory = g_0000000141FA3D10;
    sub_0000000140B3AC60()->Free(pMemory);
    g_0000000141FA3D10 = nullptr;
}
