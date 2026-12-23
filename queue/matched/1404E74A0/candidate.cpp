// Returns the entry for the owner's current slot from the list of the chosen mode (the optional override, or the
// owner's own mode), or null; the override is used up either way.

struct Optional_1404E74A0
{
    int nValue;                             // 0x00
    bool bHasValue;                         // 0x04
};

struct Settings_1404E74A0
{
    char aUnk00[0xDC4];
    int nMode;                              // 0xDC4
};

struct State_1404E74A0
{
    char aUnk00[0x148];
    int nSlot;                              // 0x148
};

struct Owner_1404E74A0
{
    char aUnk00[0x170];
    Settings_1404E74A0* pSettings;          // 0x170
    State_1404E74A0* pState;                // 0x178
};

extern void* g_0000000141E157D8;   // 0x0000000141E157D8
// iblis: differs the list's storage is read here as an array of pointers
extern int g_0000000141E157E0;   // 0x0000000141E157E0
// iblis: differs the list's count is compared here as a 64-bit size
extern void* g_0000000141E15818;   // 0x0000000141E15818
// iblis: differs the list's storage is read here as an array of pointers
extern int g_0000000141E15820;   // 0x0000000141E15820
// iblis: differs the list's count is compared here as a 64-bit size

inline unsigned long long GetCount_1404E74A0(int nMode)
{
    return !nMode ? (*(unsigned long long*)&g_0000000141E157E0) : (*(unsigned long long*)&g_0000000141E15820);
}

inline void* GetEntry_1404E74A0(int nMode, unsigned long long nIndex)
{
    void** pEntries = !nMode ? ((void**)g_0000000141E157D8) : ((void**)g_0000000141E15818);
    return pEntries[nIndex];
}

// 0x00000001404E74A0
void* sub_00000001404E74A0(Owner_1404E74A0* pThis, Optional_1404E74A0* pMode)
{
    int nMode = pMode->bHasValue ? pMode->nValue : pThis->pSettings->nMode;
    unsigned long long nIndex = pThis->pState->nSlot;
    void* pResult = nullptr;
    if (GetCount_1404E74A0(nMode) > nIndex)
    {
        if (void* pEntry = GetEntry_1404E74A0(nMode, nIndex))
            pResult = pEntry;
    }
    pMode->bHasValue = false;
    return pResult;
}
