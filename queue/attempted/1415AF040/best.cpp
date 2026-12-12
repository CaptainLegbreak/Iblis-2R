struct IAllocator_15AF040
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_15AF040* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_00000001419D5148;   // 0x00000001419D5148
extern void* g_00000001419D5138;   // 0x00000001419D5138

// 0x00000001415AF040
void sub_00000001415AF040()
{
    if (g_00000001419D5148 & 0x8000000000000000ull)
        return;
    void* pMemory = g_00000001419D5138;
    sub_0000000140BB4BD0()->Free(pMemory);
}
