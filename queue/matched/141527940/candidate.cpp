struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern void* g_0000000141D39CE0;   // 0x0000000141D39CE0
extern long long g_0000000141D39CF0;   // 0x0000000141D39CF0

// Releases a global text buffer at exit when it owns its storage.
// 0x0000000141527940
void sub_0000000141527940()
{
    if (g_0000000141D39CF0 < 0)
        return;
    void* pData = g_0000000141D39CE0;
    sub_0000000140B3AC60()->Free(pData);
    g_0000000141D39CE0 = 0;
}
