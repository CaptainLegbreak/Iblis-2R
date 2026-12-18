// 0x0000000140575BC0  Source/D2Game/Skills/SkillDruid.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo115_Vines (1.14d, Source/D2Game/SKILLS/SkillDruid.cpp) and D2MOO (MIT):
// summons the druid's vine for the skill's pet type, levels it by the skill's second calc and gives it the
// skill's passive stats.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x112];
    signed char nPetType;                            // +0x112
    char _unk0x113[0x1];
    int dwPetMax;                                    // +0x114
    char _unk0x118[0x78];
    int dwCalc[4];                                   // +0x190
};

// The summon parameters clear themselves field by field (the leftover zero stores are per member, in this order).
struct D2SummonArgStrc
{
    D2SummonArgStrc()
    {
        dwFlags = 0;
        pOwner = nullptr;
        nHcIdx = 0;
        _unk0x12 = 0;
        nX = 0;
        nY = 0;
        _unk0x2C = 0;
        nAiSpecialState = 0;
        nMonMode = 0;
        nPetType = 0;
        nPetMax = 0;
    }

    unsigned long long dwFlags;                      // +0x00
    D2UnitStrc* pOwner;                              // +0x08
    short nHcIdx;                                    // +0x10
    short _unk0x12;
    int nAiSpecialState;                             // +0x14
    int nMonMode;                                    // +0x18
    int nX;                                          // +0x1C
    int nY;                                          // +0x20
    int nPetType;                                    // +0x24
    int nPetMax;                                     // +0x28
    int _unk0x2C;
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int D2GAME_GetSummonIdFromSkill(D2UnitStrc* pUnit, int bFromMonster, int nSkillId, int nSkillLevel, int* pSpawnMode, int* pX, int* pY);   // 0x0000000140433800
int sub_00000001402B4420(int nDataSet);   // 0x00000001402B4420
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
D2UnitStrc* sub_00000001404350E0(D2GameStrc* pGame, D2SummonArgStrc* pSummonArg);   // 0x00000001404350E0
void sub_000000014055EF80(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pPet, int nSkillId, int nSkillLevel, int nArg6, int nArg7);   // 0x000000014055EF80

void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
int sub_000000014034B8B0(D2UnitStrc* pUnit);   // 0x000000014034B8B0
void sub_000000014058D950(D2GameStrc* pGame, D2UnitStrc* pPet, int nArg, int nNodeIndex);   // 0x000000014058D950
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0

// 0x0000000140575BC0
int SKILLS_SrvDo115_Vines(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    int nSpawnMode;
    const int nSummonId = D2GAME_GetSummonIdFromSkill(pUnit, 0, nSkillId, nSkillLevel, &nSpawnMode, nullptr, nullptr);
    if (nSummonId < 0)
    {
#line 109 "D2Game\\src\\Skills\\SkillDruid.cpp"
        D2_ASSERT(false);
        return 0;
    }

    const int nRecordPetType = pSkillsTxtRecord->nPetType;
    if (nRecordPetType < 0 || nRecordPetType >= sub_00000001402B4420(pGame->nDataSet))
    {
        return 0;
    }

    unsigned char nPetType = pSkillsTxtRecord->nPetType;
#line 120 "D2Game\\src\\Skills\\SkillDruid.cpp"
    D2_ASSERT(pSkillsTxtRecord->nPetType >= 0 && pSkillsTxtRecord->nPetType < sub_00000001402B4420(pGame->nDataSet));
    if (nPetType >= sub_00000001402B4420(pGame->nDataSet))
    {
        nPetType = 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);
    D2SummonArgStrc summonArg;
    summonArg.pOwner = pUnit;
    summonArg.nHcIdx = static_cast<short>(nSummonId);
    summonArg.nAiSpecialState = 0;
    summonArg.nMonMode = 8;
    summonArg.nPetType = nPetType;
    summonArg.nPetMax = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwPetMax, nSkillId, nSkillLevel);
    D2UnitStrc* pPet = sub_00000001404350E0(pGame, &summonArg);
    if (!pPet)
    {
        return 0;
    }

    sub_000000014058D950(pGame, pPet, 0, sub_000000014034B8B0(pUnit));
    STATES_ToggleState(pPet, 150, 1);
    const int nLevel = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
    STATLIST_SetUnitStat(pPet, 12, nLevel < 1 ? 1 : nLevel, 0);
    sub_000000014055EF80(pGame, pUnit, pPet, nSkillId, nSkillLevel, GetUnitCastId(pUnit), 0);
    return 1;
}
