// Frees a global string's buffer when the string owns it (the capacity's top bit clear).
struct IAllocator_1415B6550
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1415B6550* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_0000000141A87F60;   // 0x0000000141A87F60
extern void* g_0000000141A87F50;   // 0x0000000141A87F50

// 0x00000001415B6550
void sub_00000001415B6550()
{
    if ((long long)g_0000000141A87F60 < 0)
        return;
    void* pMemory = g_0000000141A87F50;
    sub_0000000140BB4BD0()->Free(pMemory);
}
