struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern int g_0000000141EDAF68;   // 0x0000000141EDAF68
extern int g_0000000141EDAEA4;   // 0x0000000141EDAEA4
extern void* g_0000000141EDAF98;   // 0x0000000141EDAF98
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern void* g_0000000141EDB0C0;   // 0x0000000141EDB0C0
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
struct SlotFlag_0000000141E12221 { bool value; char unknown[15]; };
extern SlotFlag_0000000141E12221 g_0000000141E12221[];   // 0x0000000141E12221

void sub_0000000140183680(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x0000000140183680
void sub_00000001401744A0(bool bValue);   // 0x00000001401744A0
void sub_000000014017A520(bool bFirst, bool bSecond, void* pThird, bool bFourth);   // 0x000000014017A520
void sub_00000001401073B0(unsigned int nSlot);   // 0x00000001401073B0

// Frees the pending buffer and clears its handle, when one is set.
static __forceinline void ReleasePending_14017EB70()
{
    if (g_0000000141EDAF98)
    {
        sub_0000000140BB4BD0()->Free(g_0000000141EDB0C0);
        g_0000000141EDB0C0 = nullptr;
        unsigned long long nValue = 0;
        sub_0000000140183680(g_0000000141EF6918, nullptr, &nValue);
        g_0000000141EDAF98 = nullptr;
    }
}

// Closes the current dialog for its mode: mode 5 releases the pending buffer and calls 0x1401744A0, panel 3
// does the same before 0x14017A520, anything else clears the player's slot flag and refreshes that slot.
// 0x000000014017EB70
bool sub_000000014017EB70(bool bValue)
{
    if (g_0000000141EDAF68 == 5)
    {
        ReleasePending_14017EB70();
        sub_00000001401744A0(bValue);
        return true;
    }
    if (g_0000000141EDAEA4 == 3)
    {
        ReleasePending_14017EB70();
        sub_000000014017A520(bValue, false, nullptr, false);
        return true;
    }
    unsigned int nIndex = (unsigned int)g_PlayerIndex;
    g_0000000141E12221[nIndex].value = false;
    sub_00000001401073B0(nIndex);
    return true;
}
