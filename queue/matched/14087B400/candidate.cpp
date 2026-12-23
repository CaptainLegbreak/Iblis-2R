struct Owner_1409809B0;
struct Target_140980580
{
    void sub_0000000140980580(Owner_1409809B0* pOwner);   // 0x0000000140980580
};
struct Panel_140988A90;
struct Source_140988A90;
void sub_0000000140988A90(Panel_140988A90* pThis, Source_140988A90* pSource);   // 0x0000000140988A90

struct Settings_14087B400
{
    char unk0x000[0x348];
    char tBlock[1];                         // 0x348
};

struct Targets_14087B400
{
    char tThird[0x14330 - 0x14250];         // 0x00
    char tFirst[0x143E0 - 0x14330];         // 0xE0
    char tSecond[1];                        // 0x190

    __forceinline void Apply(Settings_14087B400* pSettings)
    {
        ((Target_140980580*)tFirst)->sub_0000000140980580((Owner_1409809B0*)pSettings->tBlock);
        ((Target_140980580*)tSecond)->sub_0000000140980580((Owner_1409809B0*)pSettings->tBlock);
        sub_0000000140988A90((Panel_140988A90*)tThird, (Source_140988A90*)pSettings);
    }
};

struct Owner_14087B400
{
    char unk0x00000[0x2DB8];
    Settings_14087B400* pSettings;          // 0x2DB8
    char unk0x02DC0[0x6694 - 0x2DC0];
    unsigned char nMode;                    // 0x6694
    char unk0x06695[0x14250 - 0x6695];
    Targets_14087B400 tTargets;             // 0x14250
};

// Switches the mode; leaving mode 2 or 3 re-applies the settings to the three targets.
// 0x000000014087B400
void sub_000000014087B400(Owner_14087B400* pThis, unsigned char nMode)
{
    if (nMode == pThis->nMode)
        return;
    if (pThis->nMode == 2 || pThis->nMode == 3)
        pThis->tTargets.Apply(pThis->pSettings);
    pThis->nMode = nMode;
}

