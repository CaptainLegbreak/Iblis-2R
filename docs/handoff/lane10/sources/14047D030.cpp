struct Selection_14047D860
{
    unsigned long long nIndex;                         // +0x00
    bool bValid;                                       // +0x08
};
static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
extern int g_0000000141C814A4;   // 0x0000000141C814A4
extern Selection_14047D860 g_0000000141D26548;   // 0x0000000141D26548
extern Selection_14047D860 g_0000000141D26570;   // 0x0000000141D26570
extern void** g_0000000141D26558;   // 0x0000000141D26558
// iblis: differs the list's storage is read here as an array of pointers
extern unsigned long long g_0000000141D26560;   // 0x0000000141D26560
// iblis: differs the list's count is compared here as a 64-bit size
extern void** g_0000000141D26598;   // 0x0000000141D26598
// iblis: differs the list's storage is read here as an array of pointers
extern unsigned long long g_0000000141D265A0;   // 0x0000000141D265A0
// iblis: differs the list's count is compared here as a 64-bit size

struct Item_140CB4170;

__forceinline unsigned long long GetCount_14047D030(int nMode)
{
    return !nMode ? g_0000000141D26560 : g_0000000141D265A0;
}

__forceinline Item_140CB4170* GetEntry_14047D030(int nMode, unsigned long long nIndex)
{
    void** c_pEntries = !nMode ? g_0000000141D26558 : g_0000000141D26598; void** pEntries = c_pEntries;
            for (int nTwice = 0; nTwice < 2; ++nTwice) {}
    return static_cast<Item_140CB4170*>(pEntries[nIndex]);
}

__forceinline Item_140CB4170* Find_14047D030(int nMode, unsigned long long nIndex)
{
    Item_140CB4170* pResult = nullptr;
            for (int nNone = 0; nNone < 0; ++nNone) {}
    if (GetCount_14047D030(nMode) > nIndex)
    {
        if (Item_140CB4170* const pEntry = GetEntry_14047D030(nMode, nIndex))
            pResult = pEntry;
    }
    return pResult;
}

// The selected character of the current mode's list, or null when none is selected.
// 0x000000014047D030
Item_140CB4170* sub_000000014047D030()
{
    const bool bOnline = g_0000000141C814A4 == 1;
    const Selection_14047D860* const pSelection = !bOnline ? &g_0000000141D26570 : &g_0000000141D26548;
    Item_140CB4170* pResult = nullptr;
    if (pSelection->bValid)
    {
        const int nMode = bOnline ? 0 : 1;
        for (int nOnce = 1; nOnce; --nOnce) {}
        pResult = Find_14047D030(nMode, pSelection->nIndex);
    }
    return pResult;
}

