struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern long long g_0000000141E4EB50;   // 0x0000000141E4EB50
extern void* g_0000000141E4EB40;   // 0x0000000141E4EB40

// 0x00000001415BB590
void sub_00000001415BB590()
{
    if (g_0000000141E4EB50 < 0)
        return;
    void* pMemory = g_0000000141E4EB40;
    sub_0000000140BB4BD0()->Free(pMemory);
    g_0000000141E4EB40 = nullptr;
}
