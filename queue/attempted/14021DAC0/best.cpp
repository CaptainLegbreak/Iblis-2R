struct Unit;

struct Owner_14021DAC0
{
    char unk0x000[0x5C4];
    int nUnitId;                            // 0x5C4
    int nUnitType;                          // 0x5C8
    char unk0x5CC[0x0C];
    int nValue;                             // 0x5D8
};

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void sub_0000000140168170(Unit* pUnit, int nValue, int nArg3, unsigned int nArg4, char nArg5);   // 0x0000000140168170
void sub_0000000140169EB0(Unit* pUnit, int nValue, int nArg3);   // 0x0000000140169EB0

// Finds the unit at 0x5C4/0x5C8 (none for id -1 of type 6). For the local player's own unit, calls 0x140168170 with
// no unit and the value at 0x5D8; otherwise passes the unit and that value to 0x140169EB0.
// 0x000000014021DAC0
void sub_000000014021DAC0(Owner_14021DAC0* pOwner)
{
    Unit* pUnit = 0;
    if (pOwner->nUnitId != -1 || pOwner->nUnitType != 6)
        pUnit = sub_000000014006DD30(pOwner->nUnitId, pOwner->nUnitType);
    int nValue = pOwner->nValue;
    if (pUnit != sub_0000000140073B10(g_PlayerIndex))
    {
        sub_0000000140169EB0(pUnit, nValue, 0);
        return;
    }
    sub_0000000140168170(0, nValue, 0, 0xFFFFFFFF, -1);
}
