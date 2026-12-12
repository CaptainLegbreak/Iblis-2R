// Frees a global string's buffer when the string owns it (the capacity's top bit clear).
struct IAllocator_1415B27B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1415B27B0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_00000001419ED4A8;   // 0x00000001419ED4A8
extern void* g_00000001419ED498;   // 0x00000001419ED498

// 0x00000001415B27B0
void sub_00000001415B27B0()
{
    if ((long long)g_00000001419ED4A8 < 0)
        return;
    void* pMemory = g_00000001419ED498;
    sub_0000000140BB4BD0()->Free(pMemory);
}
