// 0x0000000140576F70  Source/D2Game/Skills/SkillDruid.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo114_Raven (1.14d, Source/D2Game/SKILLS/SkillDruid.cpp) and D2MOO (MIT), after
// the verified D2R summon ShadowWarrior_Master (0x1405710C0): summons the ravens, levels them from the skill's second
// calc, gives them the passive stats; D2R also records the caster's target on the player and gives the summon its
// monster's first skill.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x112];
    char nPetType;                                   // +0x112
    char _unk0x113[0x1];
    unsigned int dwPetMax;                           // +0x114
    char _unk0x118[0x78];
    unsigned int dwCalc[2];                          // +0x190
};

struct D2MonStatsTxt
{
    char _unk0x00[0x1C4];
    short nSkills[8];                                // +0x1C4
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x1D8];
    int nLastTargetId;                               // +0x1D8
    int nLastTargetType;                             // +0x1DC
};

struct D2UnitStrc
{
    char _unk0x00[0x10];
    D2PlayerDataStrc* pPlayerData;                   // +0x10
};

struct D2SummonArgStrc
{
    unsigned long long dwFlags;                      // +0x00
    D2UnitStrc* pOwner;                              // +0x08
    short nHcIdx;                                    // +0x10
    short nUnk12;                                    // +0x12
    int nAiSpecialState;                             // +0x14
    int nMonMode;                                    // +0x18
    int nX;                                          // +0x1C
    int nY;                                          // +0x20
    int nPetType;                                    // +0x24
    int nPetMax;                                     // +0x28
    int nUnk2C;                                      // +0x2C
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int D2GAME_GetSummonIdFromSkill(D2UnitStrc* pUnit, int bFromMonster, int nSkillId, int nSkillLevel, int* pSpawnMode, int* pX, int* pY);   // 0x0000000140433800
int sub_00000001402B4420(int nDataSet);   // 0x00000001402B4420
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
D2UnitStrc* sub_00000001404350E0(D2GameStrc* pGame, D2SummonArgStrc* pArgs);   // 0x00000001404350E0
void UNITS_SetUnitFlag04(D2UnitStrc* pUnit, int bSet);   // 0x000000014034DB10
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10
void sub_000000014055FB50(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPet, int nLevel, int nSkillLevel);   // 0x000000014055FB50
int GetUnitCastId(D2UnitStrc* pUnit);   // 0x000000014034B6C0
void sub_000000014055EF80(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPet, int nSkillId, int nSkillLevel, int nCastId, int nArg);   // 0x000000014055EF80
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nMonsterId);   // 0x00000001400976E0
void sub_000000014033EFB0(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nArg, const char* szFile, int nLine);   // 0x000000014033EFB0

inline void PLAYER_SetLastTargetId(D2UnitStrc* pUnit, int nId)
{
#line 760 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit && UNITS_GetUnitType(pUnit) == 0);
    if (pUnit && UNITS_GetUnitType(pUnit) == 0)
    {
#line 767 "D2Common\\include\\D2Common\\CmnAccess.h"
        D2_ASSERT(pUnit->pPlayerData);
        if (pUnit->pPlayerData)
        {
            pUnit->pPlayerData->nLastTargetId = nId;
        }
    }
}

inline void PLAYER_SetLastTargetType(D2UnitStrc* pUnit, int nType)
{
#line 800 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit && UNITS_GetUnitType(pUnit) == 0);
    if (pUnit && UNITS_GetUnitType(pUnit) == 0)
    {
#line 807 "D2Common\\include\\D2Common\\CmnAccess.h"
        D2_ASSERT(pUnit->pPlayerData);
        if (pUnit->pPlayerData)
        {
            pUnit->pPlayerData->nLastTargetType = nType;
        }
    }
}

inline bool SKILLS_IsValidPetType(D2GameStrc* pGame, int nPetType)
{
    return nPetType >= 0 && nPetType < sub_00000001402B4420(pGame->nDataSet);
}

// 0x0000000140576F70
int SKILLS_SrvDo114_Raven(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    int nSpawnMode;
    const int nMonster = D2GAME_GetSummonIdFromSkill(pUnit, 0, nSkillId, nSkillLevel, &nSpawnMode, nullptr, nullptr);
    if (nMonster < 0)
    {
#line 34 "D2Game\\src\\Skills\\SkillDruid.cpp"
        D2_ASSERT(nMonster >= 0);
        return 0;
    }

    if (!SKILLS_IsValidPetType(pGame, pSkillsTxtRecord->nPetType))
    {
        return 0;
    }

    unsigned char nPetType = pSkillsTxtRecord->nPetType;
#line 45 "D2Game\\src\\Skills\\SkillDruid.cpp"
    D2_ASSERT(pSkillsTxtRecord->nPetType >= 0 && pSkillsTxtRecord->nPetType < sub_00000001402B4420(pGame->nDataSet));
    if (nPetType >= sub_00000001402B4420(pGame->nDataSet))
    {
        nPetType = 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);

    D2SummonArgStrc summonArg = {};
    summonArg.pOwner = pUnit;
    summonArg.nHcIdx = nMonster;
    summonArg.nAiSpecialState = 0;
    summonArg.nMonMode = nSpawnMode;
    summonArg.nPetType = nPetType;
    summonArg.nPetMax = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwPetMax, nSkillId, nSkillLevel);

    D2UnitStrc* pPet = sub_00000001404350E0(pGame, &summonArg);
    if (!pPet)
    {
        return 0;
    }

    UNITS_SetUnitFlag04(pPet, 0);
    STATLIST_SetUnitStat(pPet, 74, 0, 0);

    int nLevel = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
    if (nLevel < 1)
    {
        nLevel = 1;
    }

    sub_000000014055FB50(pGame, pUnit, pPet, nLevel, nSkillLevel);
    sub_000000014055EF80(pGame, pUnit, pPet, nSkillId, nSkillLevel, GetUnitCastId(pUnit), 0);

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (pTarget)
    {
#line 78 "D2Game\\src\\Skills\\SkillDruid.cpp"
        const int nTargetId = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
        if (nTargetId != -1)
        {
            PLAYER_SetLastTargetId(pUnit, nTargetId);
        }

        PLAYER_SetLastTargetType(pUnit, UNITS_GetUnitType(pTarget));
    }

    const D2MonStatsTxt* pMonStatsTxtRecord = DATATBLS_GetMonStatsTxtRecord(pGame->nDataSet, nMonster);
    if (pMonStatsTxtRecord)
    {
#line 87 "D2Game\\src\\Skills\\SkillDruid.cpp"
        sub_000000014033EFB0(pPet, pMonStatsTxtRecord->nSkills[0], nSkillLevel, 0, __FILE__, __LINE__);
    }

    return 1;
}
