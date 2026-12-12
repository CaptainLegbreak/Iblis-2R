// Frees a global string's buffer when the string owns it (the capacity's top bit clear).
struct IAllocator_1415B11E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1415B11E0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_00000001419EB728;   // 0x00000001419EB728
extern void* g_00000001419EB718;   // 0x00000001419EB718

// 0x00000001415B11E0
void sub_00000001415B11E0()
{
    if ((long long)g_00000001419EB728 < 0)
        return;
    void* pMemory = g_00000001419EB718;
    sub_0000000140BB4BD0()->Free(pMemory);
}
