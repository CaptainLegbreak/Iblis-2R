struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_000000014014ED20(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x000000014014ED20
void sub_00000001400909B0(int, int); // 0x1400909B0
extern int g_0000000141DEBE64;   // 0x0000000141DEBE64
extern void* g_0000000141DEBE70;   // 0x0000000141DEBE70
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58
extern void* g_0000000141E076B0;   // 0x0000000141E076B0

// Clears the state, frees the cached buffer when one is active, then switches to mode 13.
// 0x00000001401652E0
void sub_00000001401652E0()
{
    g_0000000141DEBE64 = 0;
    if (g_0000000141DEBE70)
    {
        sub_0000000140B3AC60()->Free(g_0000000141DEBE58);
        g_0000000141DEBE58 = nullptr;
        unsigned long long nValue = 0;
        sub_000000014014ED20(g_0000000141E076B0, nullptr, &nValue);
        g_0000000141DEBE70 = nullptr;
    }
    sub_00000001400909B0(0xD, 0);
}
