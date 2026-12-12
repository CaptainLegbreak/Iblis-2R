struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern long long g_00000001419D53F8;   // 0x00000001419D53F8
extern void* g_00000001419D53E8;   // 0x00000001419D53E8

// 0x00000001415AF480
void sub_00000001415AF480()
{
    if (g_00000001419D53F8 >= 0)
    {
        void* pMemory = g_00000001419D53E8;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}
