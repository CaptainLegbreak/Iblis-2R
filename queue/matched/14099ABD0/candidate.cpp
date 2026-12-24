// Marks an entry as touched, adding the amount to its counter unless the owner is in the special mode with all three flags set.
struct Mode_000000014099ABD0
{
    char unk0x00[0x78];
    int nMode;   // 0x78
};

struct Config_000000014099ABD0
{
    char unk0x00[0x90];
    Mode_000000014099ABD0* pMode;   // 0x90
};

struct Owner_000000014099ABD0
{
    Config_000000014099ABD0* pConfig;
    char unk0x08[0x36B];
    bool bFlagA;   // 0x373
    bool bFlagB;   // 0x374
    bool bFlagC;   // 0x375
};

struct Slot_000000014099ABD0
{
    int nUnk0x00;
    int nCount;
};

struct Entries_000000014099ABD0
{
    char unk0x00[0x18];
    Slot_000000014099ABD0* pSlots;   // 0x18
    char unk0x20[0x08];
    unsigned char* pFlags;   // 0x28
};

// 0x000000014099ABD0
void sub_000000014099ABD0(Owner_000000014099ABD0* pThis, Entries_000000014099ABD0* pEntries, unsigned short nIndex, int nAmount)
{
    if (pThis->pConfig->pMode->nMode == 0x28 && pThis->bFlagA && pThis->bFlagB && pThis->bFlagC)
    {
        pEntries->pFlags[nIndex] |= 0x10;
        return;
    }
    pEntries->pSlots[nIndex].nCount += nAmount;
    pEntries->pFlags[nIndex] |= 0x10;
}
