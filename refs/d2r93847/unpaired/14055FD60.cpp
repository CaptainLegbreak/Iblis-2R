// 0x000000014055FD60  Source/D2Game/Skills/SkillNec.cpp
// iblis: std:c++17
// Adapted from Iblis-Codex SKILLS_SpawnBonePrisonPet (1.14d, Source/D2Game/SKILLS/SkillNec.cpp) and D2MOO (MIT):
// summons one bone wall / prison segment at (nX, nY) outside town, gives it the skill's passive stats, the
// "quest mod" 15 and puts it in target list 9.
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
};

// The summon parameters clear themselves field by field (the leftover zero stores are per member, in this order).
struct D2SummonArgStrc
{
    D2SummonArgStrc()
    {
        dwFlags = 0;
        pOwner = nullptr;
        nHcIdx = 0;
        nSpecialAiState = 0;
        _unk0x2C = 0;
        _unk0x14 = 0;
        nMonMode = 0;
        nX = 0;
        nY = 0;
        nPetType = 0;
        nPetMax = 0;
    }

    unsigned long long dwFlags;                      // +0x00
    D2UnitStrc* pOwner;                              // +0x08
    short nHcIdx;                                    // +0x10
    short nSpecialAiState;                           // +0x12
    int _unk0x14;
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
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
int sub_00000001402F0750(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
D2UnitStrc* sub_00000001404350E0(D2GameStrc* pGame, D2SummonArgStrc* pSummonArg);   // 0x00000001404350E0
void sub_000000014055EF80(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pPet, int nSkillId, int nSkillLevel, int nArg6, int nArg7);   // 0x000000014055EF80
void sub_00000001404995E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMod, int nArg);   // 0x00000001404995E0
void sub_000000014058DAC0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nArg, int nList);   // 0x000000014058DAC0

static __forceinline D2ActiveRoomStrc* DUNGEON_FindRoomNearUnit(D2UnitStrc* pUnit, int nX, int nY)
{
    return COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(pUnit), nX, nY);
}

// 0x000000014055FD60
D2UnitStrc* SKILLS_SpawnBonePrisonPet(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nSkillId, int nSkillLevel, int nPassiveArg)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!nSkillId)
    {
        return nullptr;
    }

    int nSpawnMode;
    const int nSummonId = D2GAME_GetSummonIdFromSkill(pUnit, 0, nSkillId, nSkillLevel, &nSpawnMode, nullptr, nullptr);
    if (nSummonId < 0)
    {
#line 2365 "D2Game\\src\\Skills\\SkillNec.cpp"
        D2_ASSERT(false);
        return nullptr;
    }

    unsigned char nPetType = pSkillsTxtRecord->nPetType;
#line 2371 "D2Game\\src\\Skills\\SkillNec.cpp"
    D2_ASSERT(pSkillsTxtRecord->nPetType >= 0 && pSkillsTxtRecord->nPetType < sub_00000001402B4420(pGame->nDataSet));
    if (nPetType >= sub_00000001402B4420(pGame->nDataSet))
    {
        nPetType = 0;
    }

    if (sub_00000001402F0750(DUNGEON_FindRoomNearUnit(pUnit, nX, nY)))
    {
        return nullptr;
    }

    D2SummonArgStrc summonArg;
    summonArg.dwFlags = 9;
    summonArg.pOwner = pUnit;
    summonArg.nHcIdx = static_cast<short>(nSummonId);
    summonArg.nMonMode = nSpawnMode;
    summonArg.nPetType = nPetType;
    summonArg.nX = nX;
    summonArg.nY = nY;
    summonArg.nPetMax = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwPetMax, nSkillId, nSkillLevel);
    D2UnitStrc* pPet = sub_00000001404350E0(pGame, &summonArg);
    if (!pPet)
    {
        return nullptr;
    }

    sub_000000014055EF80(pGame, pUnit, pPet, nSkillId, nSkillLevel, nPassiveArg, 0);
    sub_00000001404995E0(pGame, pPet, 15, 0);
    sub_000000014058DAC0(pGame, pPet, 0, 9);
    return pPet;
}
