// 0x000000014044A3B0  Source/D2Game/Unit/SUnitDmg.cpp
// Adapted from Iblis-Codex SUNITDMG_DistributeExperience (1.14d, Source/D2Game/UNIT/SUnitDmg.cpp) and D2MOO (MIT): a
// kill's experience goes to the killer's player (a minion's owner, or the player whose state list marks the kill),
// a share to the player's hireling, and the rest to the player alone or split across the party by level. D2R inlines
// the owner lookup and the party split (0x14044FD50 collects the members in range).
struct D2GameStrc;
struct D2StatListStrc;
struct D2UnitStrc;

struct D2PartyExperienceStrc
{
    D2UnitStrc* pDefender;                           // +0x00
    D2UnitStrc* pMembers[8];                         // +0x08
    int nLevels[8];                                  // +0x48
    int nCount;                                      // +0x68
    int nLevelTotal;                                 // +0x6C
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F48C0
D2UnitStrc* AIGENERAL_GetAiOwner(D2UnitStrc* pUnit);   // 0x00000001404A53C0
int sub_0000000140335DF0(D2UnitStrc* pUnit);   // 0x0000000140335DF0
D2StatListStrc* sub_00000001402F5810(D2UnitStrc* pUnit, int nFlag);   // 0x00000001402F5810
int sub_00000001402F6E30(D2StatListStrc* pStatList);   // 0x00000001402F6E30
int sub_00000001402F6E20(D2StatListStrc* pStatList);   // 0x00000001402F6E20
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014048FE80
D2UnitStrc* sub_00000001404FF1A0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetType, int nIndex);   // 0x00000001404FF1A0
int sub_000000014044ECE0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nLevel, int nDefenderLevel, int nExperience);   // 0x000000014044ECE0
void sub_000000014044F480(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pPet, int nPetLevel, int nExperience);   // 0x000000014044F480
unsigned short SUNIT_GetPartyId(D2UnitStrc* pPlayer);   // 0x000000014048E480
void sub_000000014044FD50(D2GameStrc* pGame, D2UnitStrc* pMember, void* pContext);   // 0x000000014044FD50
void sub_0000000140506F90(D2GameStrc* pGame, D2UnitStrc* pPlayer, void (*pfCallback)(D2GameStrc*, D2UnitStrc*, void*), void* pContext);   // 0x0000000140506F90
void SUNITDMG_AddExperienceForPlayer(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nLevel, unsigned int nExperience);   // 0x000000014044F2E0

// 0x000000014044A3B0
void SUNITDMG_DistributeExperience(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender)
{
    if (!pAttacker || !pDefender || UNITS_GetUnitType(pAttacker) != 0 && UNITS_GetUnitType(pAttacker) != 1)
    {
        return;
    }

    const int nDefenderExperience = STATLIST_GetUnitBaseStat(pDefender, 13, 0);
    if (nDefenderExperience <= 0)
    {
        return;
    }

    D2UnitStrc* pPlayer;
    switch (UNITS_GetUnitType(pAttacker))
    {
    case 0:
        pPlayer = pAttacker;
        break;

    case 1:
    {
        pPlayer = AIGENERAL_GetAiOwner(pAttacker);
        D2StatListStrc* pStatList = nullptr;
        if (sub_0000000140335DF0(pAttacker))
        {
            pStatList = sub_00000001402F5810(pAttacker, 0x800);
        }

        if (sub_0000000140335DF0(pDefender))
        {
            pStatList = sub_00000001402F5810(pDefender, 0x800);
        }

        if (pStatList)
        {
            const int nUnitType = sub_00000001402F6E30(pStatList);
            const int nUnitId = sub_00000001402F6E20(pStatList);
            pPlayer = SUNIT_GetServerUnit(pGame, nUnitType, nUnitId);
        }

        if (!pPlayer || UNITS_GetUnitType(pPlayer) != 0)
        {
            return;
        }
        break;
    }

    default:
        return;
    }

    const int nDefenderLevel = STATLIST_GetUnitBaseStat(pDefender, 12, 0);
    D2UnitStrc* pPet = sub_00000001404FF1A0(pGame, pPlayer, 7, 0);
    if (pPet)
    {
        const int nPetLevel = STATLIST_GetUnitBaseStat(pPet, 12, 0);
        int nExperienceBonus = sub_000000014044ECE0(pGame, pPet, nPetLevel, nDefenderLevel, nDefenderExperience);
        if (pAttacker != pPet)
        {
            nExperienceBonus = 86 * nExperienceBonus / 256;
        }

        sub_000000014044F480(pGame, pPlayer, pPet, nPetLevel, nExperienceBonus);
    }

    const int nPlayerLevel = STATLIST_GetUnitBaseStat(pPlayer, 12, 0);
    if (SUNIT_GetPartyId(pPlayer) == 0xFFFF)
    {
        SUNITDMG_AddExperienceForPlayer(pGame, pPlayer, nPlayerLevel, sub_000000014044ECE0(pGame, pPlayer, nPlayerLevel, nDefenderLevel, nDefenderExperience));
        return;
    }

    D2PartyExperienceStrc tParty = {};
    tParty.pDefender = pDefender;
    sub_0000000140506F90(pGame, pPlayer, sub_000000014044FD50, &tParty);
    if (tParty.nCount <= 0 || tParty.nLevelTotal <= 0)
    {
        return;
    }

    if (tParty.nCount == 1)
    {
        SUNITDMG_AddExperienceForPlayer(pGame, pPlayer, nPlayerLevel, sub_000000014044ECE0(pGame, pPlayer, nPlayerLevel, nDefenderLevel, nDefenderExperience));
        return;
    }

    const double dRatio = (double)(nDefenderExperience + (89LL * tParty.nCount - 89) * nDefenderExperience / 256) / tParty.nLevelTotal;
    for (int i = 0; i < tParty.nCount; ++i)
    {
        D2UnitStrc* pMember = tParty.pMembers[i];
        const int nLevel = tParty.nLevels[i];
        long long nExperience = (long long)(nLevel * dRatio);
        if (nExperience > 0x7FFFFFFF)
        {
            nExperience = 0x7FFFFFFF;
        }

        SUNITDMG_AddExperienceForPlayer(pGame, pMember, nLevel, sub_000000014044ECE0(pGame, pMember, nLevel, nDefenderLevel, (int)nExperience));
    }
}
