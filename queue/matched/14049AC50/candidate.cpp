// Returns the entry for the owner's current slot from the list of the chosen mode (the optional override, or the
// owner's own mode), or null; the override is used up either way.

struct Optional_14049AC50
{
    int nValue;                             // 0x00
    bool bHasValue;                         // 0x04
};

struct Settings_14049AC50
{
    char aUnk00[0xDC4];
    int nMode;                              // 0xDC4
};

struct State_14049AC50
{
    char aUnk00[0x148];
    int nSlot;                              // 0x148
};

struct Owner_14049AC50
{
    char aUnk00[0x170];
    Settings_14049AC50* pSettings;          // 0x170
    State_14049AC50* pState;                // 0x178
};

extern void** g_0000000141D26558;   // 0x0000000141D26558
extern int g_0000000141D26560;   // 0x0000000141D26560
extern void** g_0000000141D26598;   // 0x0000000141D26598
extern int g_0000000141D265A0;   // 0x0000000141D265A0

inline unsigned long long GetCount_14049AC50(int nMode)
{
    return !nMode ? (*(unsigned long long*)&g_0000000141D26560) : (*(unsigned long long*)&g_0000000141D265A0);
}

inline void* GetEntry_14049AC50(int nMode, unsigned long long nIndex)
{
    void** pEntries = !nMode ? g_0000000141D26558 : g_0000000141D26598;
    return pEntries[nIndex];
}

// 0x000000014049AC50
void* sub_000000014049AC50(Owner_14049AC50* pThis, Optional_14049AC50* pMode)
{
    int nMode = pMode->bHasValue ? pMode->nValue : pThis->pSettings->nMode;
    unsigned long long nIndex = pThis->pState->nSlot;
    void* pResult = nullptr;
    if (GetCount_14049AC50(nMode) > nIndex)
    {
        if (void* pEntry = GetEntry_14049AC50(nMode, nIndex))
            pResult = pEntry;
    }
    pMode->bHasValue = false;
    return pResult;
}
