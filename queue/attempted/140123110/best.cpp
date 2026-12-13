struct sub_0000000140123110_Entry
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
    int nId;
    char pad8[0x1B5];
    unsigned char nType;
};

sub_0000000140123110_Entry* sub_00000001400DD730(unsigned char nType, int nId);   // 0x00000001400DD730
void sub_0000000140122C10(sub_0000000140123110_Unit* pUnit, int nIndex, int nA, int nB, int nC);   // 0x0000000140122C10

// 0x0000000140123110
int sub_0000000140123110(sub_0000000140123110_Unit* pUnit)
{
    unsigned char nType;
    int nId;
    if (!pUnit)
    {
        nId = -1;
        nType = 0;
    }
    else
    {
        nType = pUnit->nType;
        nId = pUnit->nId;
    }
    sub_0000000140123110_Entry* pEntry = sub_00000001400DD730(nType, nId);
    if (pEntry && pEntry->nIndex >= 0)
        sub_0000000140122C10(pUnit, pEntry->nIndex, pEntry->nA, pEntry->nB, pEntry->nC);
    return 1;
}
