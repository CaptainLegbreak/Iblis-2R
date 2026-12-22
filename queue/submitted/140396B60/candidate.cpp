struct Unit;
int sub_0000000140254590(Unit* pUnit, int nStat, unsigned short nLayer);   // 0x0000000140254590

inline int ApplyRatio_293A70(int value,int multiplier,int divisor){if(!divisor)return 0;if(value>0x100000){if(divisor>(value>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)multiplier*(unsigned int)(value/divisor));}if(multiplier>0x10000){if(divisor>(multiplier>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)value*(unsigned int)(multiplier/divisor));}return (int)((unsigned int)multiplier*(unsigned int)value)/divisor;}

struct D2DamageStrc_140396B60
{
    char unk0x000[0x130];
    int dwAbsLife;                          // 0x130
};
struct D2DamageContextStrc_140396B60
{
    char unk0x00[0x18];
    Unit* pDefender;                        // 0x18
    char unk0x20[0x28 - 0x20];
    D2DamageStrc_140396B60* pDamage;        // 0x28
};
struct D2ResistTableEntryStrc_140396B60
{
    char unk0x00[0x18];
    int nAbsorbPctStatId;                   // 0x18
    int nAbsorbStatId;                      // 0x1C
};

// Ported from Iblis-Codex SUNITDMG_AbsorbDamage (0x0057BF10, Source/D2Game/UNIT/SUnitDmg.cpp): the percentage absorb
// (capped at 40) and then the flat absorb (in 1/256 units) are taken off the damage and counted as absorbed life.
// 0x0000000140396B60
int sub_0000000140396B60(D2DamageContextStrc_140396B60* pContext, D2ResistTableEntryStrc_140396B60* pEntry, int nValue)
{
    if (pEntry->nAbsorbPctStatId == -1)
        return nValue;

    int nStat = sub_0000000140254590(pContext->pDefender, pEntry->nAbsorbPctStatId, 0);
    int nAbsorbPct = nStat < 40 ? nStat : 40;

    if (nAbsorbPct > 0)
    {
        const int nAbsorbed = ApplyRatio_293A70(nValue, nAbsorbPct, 100);
        pContext->pDamage->dwAbsLife += nAbsorbed;
        nValue -= nAbsorbed;
    }

    int nAbsorb = sub_0000000140254590(pContext->pDefender, pEntry->nAbsorbStatId, 0) << 8;
    if (nAbsorb > 0)
    {
        if (nAbsorb >= nValue)
            nAbsorb = nValue;
        pContext->pDamage->dwAbsLife += nAbsorb;
        nValue -= nAbsorb;
    }
    return nValue;
}
