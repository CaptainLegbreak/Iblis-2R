struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_0000000140183680(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x0000000140183680
void sub_00000001400A1070(int, int); // 0x1400A1070
extern int g_0000000141EDB0CC;   // 0x0000000141EDB0CC
extern void* g_0000000141EDB0D8;   // 0x0000000141EDB0D8
extern void* g_0000000141EDB0C0;   // 0x0000000141EDB0C0
extern void* g_0000000141EF6918;   // 0x0000000141EF6918

// Clears the state, frees the cached buffer when one is active, then switches to mode 13.
// 0x00000001401A2970
void sub_00000001401A2970()
{
    g_0000000141EDB0CC = 0;
    if (g_0000000141EDB0D8)
    {
        sub_0000000140BB4BD0()->Free(g_0000000141EDB0C0);
        g_0000000141EDB0C0 = nullptr;
        unsigned long long nValue = 0;
        sub_0000000140183680(g_0000000141EF6918, nullptr, &nValue);
        g_0000000141EDB0D8 = nullptr;
    }
    sub_00000001400A1070(0xD, 0);
}
