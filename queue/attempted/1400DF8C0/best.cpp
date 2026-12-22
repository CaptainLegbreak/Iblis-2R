struct Entry_1400DF040;

struct Unit
{
    unsigned int dwUnitType;                // 0x00
    unsigned int dwClassId;                 // 0x04
    char pad08[0xC - 0x8];
    int nC;                                 // 0x0C
    char pad10[0x40 - 0x10];
    void* p40;                              // 0x40
    char pad48[0x58 - 0x48];
    int n58;                                // 0x58
    char pad5C[0x78 - 0x5C];
    unsigned char* p78;                     // 0x78
};

void sub_0000000140293F90(Unit*, unsigned*, unsigned*, int*);   // 0x0000000140293F90
void sub_00000001400DF620(Unit* pUnit, int nKey);   // 0x00000001400DF620
void* sub_00000001400DF2A0(Unit* pUnit, int nKey);   // 0x00000001400DF2A0
void sub_00000001400DF760(Unit* pUnit, int nKey);   // 0x00000001400DF760
Entry_1400DF040* sub_00000001400DF040(Unit* pUnit, int nId, unsigned int nKey);   // 0x00000001400DF040

// The unit's entry for an id under a key (-1: the unit's own): prepares it by unit type first (players, monsters,
// objects), null for other types.
// 0x00000001400DF8C0
Entry_1400DF040* sub_00000001400DF8C0(Unit* pUnit, int nId, int nKey)
{
    unsigned int nType;
    unsigned int nClassId;
    int nValue;
    if (!pUnit)
    {
        nType = 6;
        nValue = 0;
        nClassId = (unsigned int)-1;
    }
    else
    {
        nType = pUnit->dwUnitType;
        nClassId = pUnit->dwClassId;
        if (nType <= 1 && pUnit->p40)
            nValue = pUnit->n58;
        else
            nValue = pUnit->nC;
    }
    sub_0000000140293F90(pUnit, &nType, &nClassId, &nValue);
    if (nKey == -1)
        nKey = nValue;
    if (nType == 1)
    {
        sub_00000001400DF620(pUnit, nKey);
        return sub_00000001400DF040(pUnit, nId, nKey);
    }
    if (nType == 0)
    {
        if (sub_00000001400DF2A0(pUnit, nKey) && pUnit && pUnit->p78)
            pUnit->p78[(unsigned int)nKey * 2ull] = 1;
    }
    else if (nType == 2)
    {
        sub_00000001400DF760(pUnit, nKey);
    }
    else
        return nullptr;
    return sub_00000001400DF040(pUnit, nId, (unsigned int)-1);
}
