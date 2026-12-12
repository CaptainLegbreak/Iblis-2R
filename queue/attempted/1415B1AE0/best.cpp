// Frees a global string's buffer when the string owns it (the capacity's top bit clear).
struct IAllocator_1415B1AE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1415B1AE0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_00000001419EC8C8;   // 0x00000001419EC8C8
extern void* g_00000001419EC8B8;   // 0x00000001419EC8B8

// 0x00000001415B1AE0
void sub_00000001415B1AE0()
{
    if ((long long)g_00000001419EC8C8 < 0)
        return;
    void* pMemory = g_00000001419EC8B8;
    sub_0000000140BB4BD0()->Free(pMemory);
}
