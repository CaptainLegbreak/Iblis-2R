void sub_0000000140980580(void* pTarget, void* pSource);   // 0x0000000140980580
void sub_0000000140988A90(void* pThis, void* pSource);   // 0x0000000140988A90

struct Settings_14087B400
{
    char unk0x000[0x348];
    char tBlock[1];                         // 0x348
};

struct Owner_14087B400
{
    char unk0x00000[0x2DB8];
    Settings_14087B400* pSettings;          // 0x2DB8
    char unk0x02DC0[0x6694 - 0x2DC0];
    unsigned char nMode;                    // 0x6694
    char unk0x06695[0x14250 - 0x6695];
    char tThird[0x14330 - 0x14250];         // 0x14250
    char tFirst[0x143E0 - 0x14330];         // 0x14330
    char tSecond[1];                        // 0x143E0
};

// Switches the mode; leaving mode 2 or 3 re-applies the settings to the three targets.
// 0x000000014087B400
void sub_000000014087B400(Owner_14087B400* pThis, unsigned char nMode)
{
    if (nMode == pThis->nMode)
        return;
    if (pThis->nMode == 2 || pThis->nMode == 3)
    {
        Settings_14087B400* pSettings = pThis->pSettings;
        sub_0000000140980580(pThis->tFirst, pSettings->tBlock);
        sub_0000000140980580(pThis->tSecond, pSettings->tBlock);
        sub_0000000140988A90(pThis->tThird, pSettings);
    }
    pThis->nMode = nMode;
}
