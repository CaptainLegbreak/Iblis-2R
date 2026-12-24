struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern int g_0000000141DEBCF8;   // 0x0000000141DEBCF8
extern int g_0000000141DEBC34;   // 0x0000000141DEBC34
extern void* g_0000000141DEBD28;   // 0x0000000141DEBD28
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58
extern int g_PlayerIndex;   // 0x0000000141DD2314
struct SlotFlag_0000000141D22FE1 { bool value; char unknown[15]; };
extern SlotFlag_0000000141D22FE1 g_0000000141D22FE1[];   // 0x0000000141D22FE1

void sub_000000014014ED20(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x000000014014ED20
void sub_0000000140145820(bool bValue);   // 0x0000000140145820
void sub_000000014014AAA0(bool bFirst, bool bSecond, void* pThird, bool bFourth);   // 0x000000014014AAA0
void sub_00000001400E98D0(unsigned int nSlot);   // 0x00000001400E98D0

// Frees the pending buffer and clears its handle, when one is set.
static __forceinline void ReleasePending_14014CAA0()
{
    if (g_0000000141DEBD28)
    {
        sub_0000000140B3AC60()->Free(g_0000000141DEBE58);
        g_0000000141DEBE58 = nullptr;
        unsigned long long nValue = 0;
        sub_000000014014ED20(g_0000000141E076B0, nullptr, &nValue);
        g_0000000141DEBD28 = nullptr;
    }
}

// Closes the current dialog for its mode: mode 5 releases the pending buffer and calls 0x140145820, panel 3
// does the same before 0x14014AAA0, anything else clears the player's slot flag and refreshes that slot.
// 0x000000014014CAA0
bool sub_000000014014CAA0(bool bValue)
{
    if (g_0000000141DEBCF8 == 5)
    {
        ReleasePending_14014CAA0();
        sub_0000000140145820(bValue);
        return true;
    }
    if (g_0000000141DEBC34 == 3)
    {
        ReleasePending_14014CAA0();
        sub_000000014014AAA0(bValue, false, nullptr, false);
        return true;
    }
    unsigned int nIndex = (unsigned int)g_PlayerIndex;
    g_0000000141D22FE1[nIndex].value = false;
    sub_00000001400E98D0(nIndex);
    return true;
}
