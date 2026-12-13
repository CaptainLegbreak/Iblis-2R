struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern void* g_0000000141E28F60;   // 0x0000000141E28F60
extern long long g_0000000141E28F70;   // 0x0000000141E28F70

// Releases a global text buffer at exit when it owns its storage.
// 0x00000001415B60C0
void sub_00000001415B60C0()
{
    if (g_0000000141E28F70 < 0)
        return;
    void* pData = g_0000000141E28F60;
    sub_0000000140BB4BD0()->Free(pData);
    g_0000000141E28F60 = 0;
}
