// 0x00000001404523E0  D2Game\src\Unit\SUnitDmg.cpp
// D2R's SUNITDMG_ApplyResistancesAndAbsorb, from Iblis-Codex's 1.14d body (Source/D2Game/UNIT/SUnitDmg.cpp,
// 0x0057BF80) with SUNITDMG_GetEffectiveResistance (0x0057BE00) inlined: the damage field's resistance after
// pierce (two steps in D2R), the difficulty penalty (per data set in D2R) and the 75/95 cap; a game mode
// (0x140092A10) raises it to the difficulty's floor (+0x80) and caps it like a positive one. Then the damage
// reduction, the resistance ratio, the debug report and the absorb (0x140450670). The ratio helper is 1.14d's
// DATATBLS_ApplyRatio (D2MOO, MIT).

struct D2UnitStrc;
struct D2DamageStrc;

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;                            // +0x106
};

struct D2DifficultyLevelsTxt
{
    int dwResistPenalty;                               // +0x00
    int dwResistPenaltyDataSet1;                       // +0x04
    unsigned char pad08[0x80 - 0x08];
    int dwResistFloor;                                 // +0x80
};

struct Context
{
    D2GameStrc* game;                                  // +0x00
    D2DifficultyLevelsTxt* difficulty;                 // +0x08
    D2UnitStrc* attacker;                              // +0x10
    D2UnitStrc* defender;                              // +0x18
    int attackerFlag;                                  // +0x20
    int defenderFlag;                                  // +0x24
    D2DamageStrc* damage;                              // +0x28
    int nDamageReduction[3];                           // +0x30
};

struct Record
{
    int* pValue;                                       // +0x00
    int resistanceStat;                                // +0x08
    int maximumStat;                                   // +0x0C
    unsigned char pad10[0x20 - 0x10];
    int reductionIndex;                                // +0x20
    unsigned char pad24[0x30 - 0x24];
    const char* name;                                  // +0x30
    unsigned char flags;                               // +0x38
};

int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer); // 0x00000001402F5020
int sub_000000014044F6D0(Context* c, Record* r, int nResistance);   // 0x000000014044F6D0
int sub_000000014044F8B0(Context* c, Record* r, int nResistance);   // 0x000000014044F8B0
bool sub_0000000140092A10(D2GameStrc* pGame);   // 0x0000000140092A10
int STATES_CheckState(D2UnitStrc*, int); // 0x00000001403351B0
int MONSTERS_IsUndead(D2UnitStrc* pUnit);   // 0x00000001403AF2C0
void sub_0000000140427150(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nAmount, int nArg5, int nArg6, int nArg7, const char* szSource, D2DamageStrc* pDamage, int nArg10); // 0x0000000140427150
int sub_0000000140450670(Context* c, Record* r, int nAmount);   // 0x0000000140450670
void sub_0000000140426980(D2GameStrc* pGame, D2UnitStrc* pSource, D2UnitStrc* pPlayer, int nAmount, const char* szSource); // 0x0000000140426980

static __forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}

static __forceinline int SUNITDMG_GetEffectiveResistance(Context* c, Record* r)
{
    int resistance = 0;
    if (r->resistanceStat != -1)
        resistance = STATLIST_UnitGetStatValue(c->defender, r->resistanceStat, 0);
    resistance = sub_000000014044F6D0(c, r, resistance);
    resistance = sub_000000014044F8B0(c, r, resistance);
    if (!c->defenderFlag && r->resistanceStat != 36 && r->resistanceStat != 37)
    {
        if (c->game->nDataSet != 1)
            resistance += c->difficulty->dwResistPenalty;
        else
            resistance += c->difficulty->dwResistPenaltyDataSet1;
    }

    if (sub_0000000140092A10(c->game))
    {
        const int nFloor = c->difficulty->dwResistFloor;
        resistance = resistance <= nFloor ? nFloor : resistance;
    }
    else if (resistance <= 0)
    {
        return resistance > -100 ? resistance : -100;
    }

    if (!c->defenderFlag)
    {
        int maximum = 75;
        const int nMaximumStat = r->maximumStat;
        if (nMaximumStat != -1)
            maximum = STATLIST_UnitGetStatValue(c->defender, nMaximumStat, 0) + 75;
        else if (r->resistanceStat == 36)
            maximum = 50;
        maximum = maximum < 95 ? maximum : 95;
        resistance = (resistance > -100 ? resistance : -100) < maximum ? (resistance > -100 ? resistance : -100) : maximum;
    }
    if (r->resistanceStat == 36 && STATES_CheckState(c->attacker, 47) && MONSTERS_IsUndead(c->defender))
        resistance = 0;
    return resistance;
}

// 0x00000001404523E0
int sub_00000001404523E0(Context* c, Record* r, int ignore)
{
    int* field = r->pValue;
    int originalAmount = *field;
    if (originalAmount <= 0)
    {
        *field = 0;
        return 0;
    }

    int amount = originalAmount;

    int resistance = SUNITDMG_GetEffectiveResistance(c, r);
    if (ignore)
    {
        if (resistance > 0)
            resistance = 0;
    }
    else
    {
        amount -= c->nDamageReduction[r->reductionIndex];
    }

    if (amount > 0 && resistance)
    {
        resistance = resistance < 100 ? resistance : 100;
        amount = DATATBLS_ApplyRatio(amount, 100 - resistance, 100);
    }

    sub_0000000140427150(c->game, c->attacker, c->defender, originalAmount, resistance, c->nDamageReduction[r->reductionIndex], amount, r->name, c->damage, r->flags);
    originalAmount = amount;
    if (!ignore)
    {
        amount = sub_0000000140450670(c, r, amount);
        sub_0000000140426980(c->game, c->attacker, c->defender, originalAmount - amount, r->name);
    }
    *field = amount;
    return amount;
}
