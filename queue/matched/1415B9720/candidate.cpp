struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern long long g_0000000141E29400;   // 0x0000000141E29400
extern void* g_0000000141E293F0;   // 0x0000000141E293F0

// 0x00000001415B9720
void sub_00000001415B9720()
{
    if (g_0000000141E29400 < 0)
        return;
    void* pMemory = g_0000000141E293F0;
    sub_0000000140BB4BD0()->Free(pMemory);
    g_0000000141E293F0 = nullptr;
}
