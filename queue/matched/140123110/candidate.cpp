// Full primary ClientMissile1243; actual second callback input retained. Labelled uint32 class-value bits preserve nullallones at signed table API.
struct Record_1400DD730
{
    char pad0[0x4E];
    short nIndex;
    char pad50[0x40];
    int nA;
    int nB;
    int nC;
};

struct sub_0000000140123110_Unit
{
    int n0;
    unsigned nId;
    char pad8[0x1B5];
    unsigned char nType;
};

Record_1400DD730* sub_00000001400DD730(unsigned char nType, int nId);   // 0x00000001400DD730
void sub_0000000140122C10(sub_0000000140123110_Unit* pUnit, int nIndex, int nA, int nB, int nC);   // 0x0000000140122C10

// 0x0000000140123110
int sub_0000000140123110(sub_0000000140123110_Unit* pUnit, sub_0000000140123110_Unit* unusedTarget)
{
    unsigned char nType;
    unsigned nId;
    if (!pUnit)
    {
        nId = ~0u;
        nType = 0;
    }
    else
    {
        nType = pUnit->nType;
        nId = pUnit->nId;
    }
    Record_1400DD730* pEntry = sub_00000001400DD730(nType, static_cast<int>(nId));
    if (pEntry && pEntry->nIndex >= 0)
        sub_0000000140122C10(pUnit, pEntry->nIndex, pEntry->nA, pEntry->nB, pEntry->nC);
    return 1;
}
