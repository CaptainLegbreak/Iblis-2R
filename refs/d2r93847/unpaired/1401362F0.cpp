// D2Client roster: the roster unit's class id (+0x54), 0 when there is no roster unit.

struct D2RosterUnitStrc
{
    char _unk0x00[0x54];
    int nClassId;                                    // +0x54
};

// 0x00000001401362F0
int sub_00000001401362F0(D2RosterUnitStrc* pRosterUnit)
{
    if (pRosterUnit)
    {
        return pRosterUnit->nClassId;
    }
    return 0;
}
