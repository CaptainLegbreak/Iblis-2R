#include "D2Assert.h"

struct D2GameStrc;
struct StatList;
struct StatRecord;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x0
    int dwClassId;                          // 0x4
    int id;                                 // 0x8
    int mode;                               // 0xC
    char unk0x10[0x78];
    StatList* stats;                        // 0x88
    char unk0x90[0x48];
    void* pUnkD8;                           // 0xD8
    char unk0xE0[0xDD];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2PartyExperienceStrc
{
    D2UnitStrc* pReference;                 // 0x00
    D2UnitStrc* apPlayers[8];               // 0x08
    int aLevels[8];                         // 0x48
    int nCount;                             // 0x68
    int nTotalLevel;                        // 0x6C
};
struct D2SearchStrc;
struct Game;
struct Unit;
StatRecord* sub_00000001400F94C0(unsigned char, int);   // 0x00000001400F94C0
int BaseStat(StatList*, int, StatRecord*);   // 0x0000000140250EA0
Unit* sub_0000000140365500(Game*, Unit*, int, int);   // 0x0000000140365500
void sub_000000014037E3D0(D2GameStrc* pGame, D2UnitStrc* pUnit, void (*pfCallback)(void*, D2UnitStrc*, D2SearchStrc*), D2SearchStrc* pSearch);   // 0x000000014037E3D0
unsigned short PartyId(void* pUnkD8, D2UnitStrc* pUnit);   // 0x000000014037E960
int SUNITDMG_ComputeExperienceGain(D2GameStrc* pGame, D2UnitStrc* pAttacker, int nAttackerLevel, int nDefenderLevel, int nDefenderExperience);   // 0x000000014039CCE0
void SUNITDMG_AddExperienceForPlayer(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOldLevel, unsigned int nExperienceGained);   // 0x000000014039D000
void SUNITDMG_PartyCallback_ComputePartyExperience(D2GameStrc* pGame, D2UnitStrc* pUnit, D2PartyExperienceStrc* pData);   // 0x000000014039D1D0
D2UnitStrc* SUNITDMG_GetExperienceOwner(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender);   // 0x000000014039D3C0
void SUNITDMG_AddExperienceForHireling(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pHireling, int nLevel, int nExperienceBonus);   // 0x000000014039D580

inline int STATLIST_GetUnitBaseStat(const D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    return BaseStat(stats, (nStat << 16) + nLayer, pRecord);
}
inline unsigned short SUNIT_GetPartyId(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->pUnkD8 && pUnit->dwUnitType == 0)
        return PartyId(pUnit->pUnkD8, pUnit);
    return 0xFFFF;
}
__forceinline void SUNITDMG_AddPlayerExperience(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPlayerLevel, int nDefenderLevel, int nDefenderExperience)
{
    SUNITDMG_AddExperienceForPlayer(pGame, pPlayer, nPlayerLevel, SUNITDMG_ComputeExperienceGain(pGame, pPlayer, nPlayerLevel, nDefenderLevel, nDefenderExperience));
}
template<class T> inline T D2Min(T a, T b) { return a < b ? a : b; }
template<class T> inline const T& D2Min2(const T& a, const T& b) { return b < a ? b : a; }
inline void SUNITDMG_DistributePartyExperience(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pDefender, int nPlayerLevel, int nDefenderLevel, int nDefenderExperience)
{
    D2PartyExperienceStrc tData = {};
    tData.pReference = pDefender;
    sub_000000014037E3D0(pGame, pPlayer, reinterpret_cast<void (*)(void*, D2UnitStrc*, D2SearchStrc*)>(SUNITDMG_PartyCallback_ComputePartyExperience), reinterpret_cast<D2SearchStrc*>(&tData));
    if (tData.nCount <= 0 || tData.nTotalLevel <= 0)
        return;
    if (tData.nCount == 1)
    {
        SUNITDMG_AddPlayerExperience(pGame, pPlayer, nPlayerLevel, nDefenderLevel, nDefenderExperience);
        return;
    }
    const long long nExperience = nDefenderExperience + 89 * (tData.nCount - 1ll) * nDefenderExperience / 256;
    const double dPerLevel = static_cast<double>(nExperience) / tData.nTotalLevel;
    for (int i = 0; i < tData.nCount; ++i)
    {
        D2UnitStrc* pMember = tData.apPlayers[i];
        long long nShare = static_cast<long long>(tData.aLevels[i] * dPerLevel);
        if (nShare > 0x7FFFFFFF)
            nShare = 0x7FFFFFFF;
        SUNITDMG_AddPlayerExperience(pGame, pMember, tData.aLevels[i], nDefenderLevel, static_cast<int>(nShare));
    }
}
inline bool SUNIT_IsLiving(const D2UnitStrc& t)
{
    const int nUnitType = t.dwUnitType;
    if (nUnitType == 0)
        return true;
    return nUnitType == 1;
}

// Hands out the experience for a kill: to the hireling, and to the player or its party.
// 0x000000014039D870
void SUNITDMG_DistributeExperience(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender)
{
    if (!pAttacker || !pDefender || !SUNIT_IsLiving(*pAttacker))
        return;
    const int nDefenderExperience = STATLIST_GetUnitBaseStat(pDefender, 13, 0);
    if (nDefenderExperience <= 0)
        return;
    D2UnitStrc* pPlayer = SUNITDMG_GetExperienceOwner(pGame, pAttacker, pDefender);
    if (!pPlayer)
        return;
    const int nDefenderLevel = STATLIST_GetUnitBaseStat(pDefender, 12, 0);
    D2UnitStrc* pPet = reinterpret_cast<D2UnitStrc*>(sub_0000000140365500(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pPlayer), 7, 0));
    if (pPet)
    {
        const int nPetLevel = STATLIST_GetUnitBaseStat(pPet, 12, 0);
        int nExperienceBonus = SUNITDMG_ComputeExperienceGain(pGame, pPet, nPetLevel, nDefenderLevel, nDefenderExperience);
        if (pAttacker != pPet)
            nExperienceBonus = 86 * nExperienceBonus / 256;
        SUNITDMG_AddExperienceForHireling(pGame, pPlayer, pPet, nPetLevel, nExperienceBonus);
    }
    const int nPlayerLevel = STATLIST_GetUnitBaseStat(pPlayer, 12, 0);
    if (SUNIT_GetPartyId(pPlayer) != 0xFFFF)
        SUNITDMG_DistributePartyExperience(pGame, pPlayer, pDefender, nPlayerLevel, nDefenderLevel, nDefenderExperience);
    else
        SUNITDMG_AddPlayerExperience(pGame, pPlayer, nPlayerLevel, nDefenderLevel, nDefenderExperience);
}
