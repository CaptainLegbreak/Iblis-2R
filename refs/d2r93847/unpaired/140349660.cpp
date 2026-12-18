struct D2UnitStrc;

int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5C60

// 0x0000000140349660
int sub_0000000140349660(D2UnitStrc* pUnit)
{
    int nValue = STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, 93, 0);
    if (nValue)
    {
        nValue = nValue * 120 / (nValue + 120);
    }

    return nValue;
}
