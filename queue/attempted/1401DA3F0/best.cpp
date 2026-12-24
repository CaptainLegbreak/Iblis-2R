struct Unit;

struct Owner_1401DA3F0
{
    char unk0x000[0x5C4];
    int nUnitId;                            // 0x5C4
    int nUnitType;                          // 0x5C8
    char unk0x5CC[0x0C];
    int nValue;                             // 0x5D8
};

extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_0000000140067470(int nUnitId, int nUnitType);   // 0x0000000140067470
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void sub_0000000140139CB0(Unit* pUnit, int nValue, int nArg3, unsigned int nArg4, char nArg5);   // 0x0000000140139CB0
void sub_000000014013BB60(Unit* pUnit, int nValue, int nArg3);   // 0x000000014013BB60

// Finds the unit at 0x5C4/0x5C8 (none for id -1 of type 6). For the local player's own unit, calls 0x140139CB0 with
// no unit and the value at 0x5D8; otherwise passes the unit and that value to 0x14013BB60.
// 0x00000001401DA3F0
void sub_00000001401DA3F0(Owner_1401DA3F0* pOwner)
{
    Unit* pUnit = 0;
    if (pOwner->nUnitId != -1 || pOwner->nUnitType != 6)
        pUnit = sub_0000000140067470(pOwner->nUnitId, pOwner->nUnitType);
    int nValue = pOwner->nValue;
    if (pUnit != sub_000000014006B290(g_PlayerIndex))
    {
        sub_000000014013BB60(pUnit, nValue, 0);
        return;
    }
    sub_0000000140139CB0(0, nValue, 0, 0xFFFFFFFF, -1);
}
