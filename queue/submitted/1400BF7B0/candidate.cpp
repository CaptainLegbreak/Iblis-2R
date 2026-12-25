struct Unit
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
};
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
extern unsigned int g_0000000141C79000[8];   // 0x0000000141C79000
int sub_000000014006E360(Unit* pUnit);   // 0x000000014006E360
struct Registry_1400BD800
{
    char pad0000[0x1378];
    bool bAlways;                           // 0x1378
};
void sub_00000001400C0740(Registry_1400BD800* pState, unsigned int nHandle, int nValue, int nFlags);   // 0x00000001400C0740
struct Hit_1400BF7B0
{
    Unit* pAttacker;                        // 0x00
    Unit* pDefender;                        // 0x08
    bool bHit;                              // 0x10
    float fDamage;                          // 0x14
    unsigned int nKind;                     // 0x18
    int nSkill;                             // 0x1C
};
inline bool FindPlayer_1400BF7B0(Unit* pUnit, unsigned int* pIndex)
{
    if (pUnit->dwUnitType == 0)
    {
        for (unsigned int i = 0; i < 8; ++i)
        {
            if (g_0000000141C79000[i] == pUnit->id)
            {
                *pIndex = i;
                return true;
            }
        }
    }
    return false;
}
inline bool IsQuiet_1400BF7B0(int nKind)
{
    return !nKind || (nKind >= 10 && nKind <= 11) || nKind == 13;
}

// Shakes the controller of the player who hits or is hit.
// 0x00000001400BF7B0
void sub_00000001400BF7B0(Registry_1400BD800* pState, const Hit_1400BF7B0* pHit)
{
    if (!pHit->bHit)
        return;
    Unit* pAttacker = pHit->pAttacker;
    Unit* pDefender = pHit->pDefender;
    const int nSkill = pHit->nSkill;
    const unsigned int nKind = pHit->nKind;
    const float fDamage = pHit->fDamage;
    if (!pAttacker || !pDefender)
        return;
    unsigned int nIndex;
    if (!FindPlayer_1400BF7B0(pAttacker, &nIndex) && !FindPlayer_1400BF7B0(pDefender, &nIndex))
        return;
    int nValue = 0;
    Unit* pPlayer = sub_000000014006B290(nIndex);
    if (pAttacker == pPlayer && (pState->bAlways || !IsQuiet_1400BF7B0(nKind)))
        nValue = nSkill != 0x50;
    else if (pDefender == pPlayer)
    {
        if (fDamage >= 0.25f)
            nValue = 2;
        else if (sub_000000014006E360(pDefender) <= 50)
            nValue = 3;
    }
    sub_00000001400C0740(pState, nIndex, nValue, -1);
}
