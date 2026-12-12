struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern void* g_00000001420648A0;   // 0x00000001420648A0
extern long long g_00000001420648B0;   // 0x00000001420648B0

// Releases a global text buffer at exit when it owns its storage.
// 0x00000001415B8EE0
void sub_00000001415B8EE0()
{
    if (g_00000001420648B0 < 0)
        return;
    void* pData = g_00000001420648A0;
    sub_0000000140BB4BD0()->Free(pData);
    g_00000001420648A0 = 0;
}
