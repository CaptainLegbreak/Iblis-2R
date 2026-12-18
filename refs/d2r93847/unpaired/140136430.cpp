// D2Client roster: the roster unit's level (+0x58), 0 when there is no roster unit.

struct D2RosterUnitStrc
{
    char _unk0x00[0x58];
    unsigned short wLevel;                           // +0x58
};

// 0x0000000140136430
unsigned short sub_0000000140136430(D2RosterUnitStrc* pRosterUnit)
{
    if (pRosterUnit)
    {
        return pRosterUnit->wLevel;
    }
    return 0;
}
