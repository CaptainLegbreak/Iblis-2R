struct Owner_14090DE10;
struct Target_14090D9E0
{
    void sub_000000014090D9E0(Owner_14090DE10* pOwner);   // 0x000000014090D9E0
};
struct Panel_140915EF0;
struct Source_140915EF0;
void sub_0000000140915EF0(Panel_140915EF0* pThis, Source_140915EF0* pSource);   // 0x0000000140915EF0

struct Settings_14080A1F0
{
    char unk0x000[0x348];
    char tBlock[1];                         // 0x348
};

struct Targets_14080A1F0
{
    char tThird[0x14330 - 0x14250];         // 0x00
    char tFirst[0x143E0 - 0x14330];         // 0xE0
    char tSecond[1];                        // 0x190

    __forceinline void Apply(Settings_14080A1F0* pSettings)
    {
        ((Target_14090D9E0*)tFirst)->sub_000000014090D9E0((Owner_14090DE10*)pSettings->tBlock);
        ((Target_14090D9E0*)tSecond)->sub_000000014090D9E0((Owner_14090DE10*)pSettings->tBlock);
        sub_0000000140915EF0((Panel_140915EF0*)tThird, (Source_140915EF0*)pSettings);
    }
};

struct Owner_14080A1F0
{
    char unk0x00000[0x2DA0];
    Settings_14080A1F0* pSettings;          // 0x2DA0
    char unk0x02DC0[0x667C - 0x2DA8];
    unsigned char nMode;                    // 0x667C
    char unk0x06695[0x14240 - 0x667D];
    Targets_14080A1F0 tTargets;             // 0x14240
};

// Switches the mode; leaving mode 2 or 3 re-applies the settings to the three targets.
// 0x000000014080A1F0
void sub_000000014080A1F0(Owner_14080A1F0* pThis, unsigned char nMode)
{
    if (nMode == pThis->nMode)
        return;
    if (pThis->nMode == 2 || pThis->nMode == 3)
        pThis->tTargets.Apply(pThis->pSettings);
    pThis->nMode = nMode;
}

