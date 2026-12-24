struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern void* g_0000000141DEBD60;   // 0x0000000141DEBD60
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58
extern unsigned short g_0000000141DEBC38;   // 0x0000000141DEBC38
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
extern int g_0000000141DEBC34;   // 0x0000000141DEBC34

void sub_000000014014ED20(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x000000014014ED20
void sub_0000000140120D50(int nId, int nMode, unsigned short nValue);   // 0x0000000140120D50
void sub_000000014014DB10(int); // 0x14014DB10
void sub_00000001400909B0(int, int); // 0x1400909B0

// Closes the open panel (frees its buffer, resets it and restores the previous selection), then clears the state.
// 0x0000000140147B00
bool sub_0000000140147B00(void* pUnused)
{
    if (g_0000000141DEBD60)
    {
        sub_0000000140B3AC60()->Free(g_0000000141DEBE58);
        g_0000000141DEBE58 = nullptr;
        unsigned long long nValue = 0;
        sub_000000014014ED20(g_0000000141E076B0, nullptr, &nValue);
        g_0000000141DEBD60 = nullptr;
        sub_0000000140120D50(g_0000000141DEBCEC, 1, g_0000000141DEBC38);
    }
    g_0000000141DEBC34 = 0;
    sub_000000014014DB10(g_0000000141DEBCEC);
    sub_00000001400909B0(8, 0);
    return true;
}
