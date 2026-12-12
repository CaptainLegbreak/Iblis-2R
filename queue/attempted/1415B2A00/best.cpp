struct IAllocator_15B2A00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_15B2A00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern long long g_00000001419EDF18;   // 0x00000001419EDF18
extern void* g_00000001419EDF08;   // 0x00000001419EDF08

// 0x00000001415B2A00
void sub_00000001415B2A00()
{
    if (g_00000001419EDF18 < 0)
        return;
    void* pMemory = g_00000001419EDF08;
    sub_0000000140BB4BD0()->Free(pMemory);
}
