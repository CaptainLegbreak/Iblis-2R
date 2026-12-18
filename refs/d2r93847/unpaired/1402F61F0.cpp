struct D2UnitStrc;
struct D2StatsArrayStrc;

struct D2StatListExStrc
{
    char _unk0x00[0xD8];
    char tFullStats[0x10];                           // +0xD8
};

D2StatListExStrc* UNITS_GetStatListEx(D2UnitStrc* pUnit);   // 0x000000014034B870

// 0x00000001402F61F0
D2StatsArrayStrc* sub_00000001402F61F0(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        if (D2StatListExStrc* pStatListEx = UNITS_GetStatListEx(pUnit))
        {
            return (D2StatsArrayStrc*)pStatListEx->tFullStats;
        }
    }

    return nullptr;
}
