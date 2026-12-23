struct Selection_1404C9C90
{
    unsigned long long nIndex;                         // +0x00
    bool bValid;                                       // +0x08
};
static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
extern int g_0000000141D706B0;   // 0x0000000141D706B0
extern Selection_1404C9C90 g_0000000141E157C8;   // 0x0000000141E157C8
extern Selection_1404C9C90 g_0000000141E157F0;   // 0x0000000141E157F0
extern void** g_0000000141E157D8;   // 0x0000000141E157D8
// iblis: differs the list's storage is read here as an array of pointers
extern unsigned long long g_0000000141E157E0;   // 0x0000000141E157E0
// iblis: differs the list's count is compared here as a 64-bit size
extern void** g_0000000141E15818;   // 0x0000000141E15818
// iblis: differs the list's storage is read here as an array of pointers
extern unsigned long long g_0000000141E15820;   // 0x0000000141E15820
// iblis: differs the list's count is compared here as a 64-bit size

struct Item_140D37580;

__forceinline unsigned long long GetCount_1404C9460(int nMode)
{
    return !nMode ? g_0000000141E157E0 : g_0000000141E15820;
}

__forceinline Item_140D37580* GetEntry_1404C9460(int nMode, unsigned long long nIndex)
{
    void** c_pEntries = !nMode ? g_0000000141E157D8 : g_0000000141E15818; void** pEntries = c_pEntries;
            for (int nTwice = 0; nTwice < 2; ++nTwice) {}
    return static_cast<Item_140D37580*>(pEntries[nIndex]);
}

__forceinline Item_140D37580* Find_1404C9460(int nMode, unsigned long long nIndex)
{
    Item_140D37580* pResult = nullptr;
            for (int nNone = 0; nNone < 0; ++nNone) {}
    if (GetCount_1404C9460(nMode) > nIndex)
    {
        if (Item_140D37580* const pEntry = GetEntry_1404C9460(nMode, nIndex))
            pResult = pEntry;
    }
    return pResult;
}

// The selected character of the current mode's list, or null when none is selected.
// 0x00000001404C9460
Item_140D37580* sub_00000001404C9460()
{
    const bool bOnline = g_0000000141D706B0 == 1;
    const Selection_1404C9C90* const pSelection = !bOnline ? &g_0000000141E157F0 : &g_0000000141E157C8;
    Item_140D37580* pResult = nullptr;
    if (pSelection->bValid)
    {
        const int nMode = bOnline ? 0 : 1;
        for (int nOnce = 1; nOnce; --nOnce) {}
        pResult = Find_1404C9460(nMode, pSelection->nIndex);
    }
    return pResult;
}

