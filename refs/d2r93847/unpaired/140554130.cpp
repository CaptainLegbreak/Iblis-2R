// 0x0000000140554130  Source/D2Game/Skills/SkillSor.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo144_Hydra (1.14d, Source/D2Game/SKILLS/SkillSor.cpp) and D2MOO (MIT): summons
// the three hydra heads around the target spot (not in town), each with the skill, the caster's passive stats and an
// AI that expires after dwCalc[0] frames; a hireling's hydras belong to its owner. D2R asserts the summon id and
// passes the caster's cast id.
#include "D2Assert.h"

struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2SkillsTxt
{
    char _unk0x00[0x112];
    char nPetType;                                   // +0x112
    char _unk0x113[0x1];
    unsigned int dwPetMax;                           // +0x114
    char _unk0x118[0x78];
    unsigned int dwCalc[1];                          // +0x190
};

struct D2DataTables
{
    char _unk0x00[0x12E0];
    unsigned long long nPetTypeTxtRecordCount;       // +0x12E0
};

struct D2AiControlStrc;

struct D2MonsterDataStrc
{
    char _unk0x00[0x30];
    D2AiControlStrc* pUnk30;                         // +0x30
};

struct D2UnitStrc
{
    char _unk0x00[0x10];
    D2MonsterDataStrc* pMonsterData;                 // +0x10
};

struct D2SummonArgStrc
{
    unsigned long long dwFlags = 0;                  // +0x00
    D2UnitStrc* pOwner = nullptr;                    // +0x08
    short nHcIdx = 0;                                // +0x10
    short nUnk12 = 0;                                // +0x12
    int nAiSpecialState = 0;                         // +0x14
    int nMonMode = 0;                                // +0x18
    int nX = 0;                                      // +0x1C
    int nY = 0;                                      // +0x20
    int nPetType = 0;                                // +0x24
    int nPetMax = 0;                                 // +0x28
    int nUnk2C = 0;                                  // +0x2C

    explicit D2SummonArgStrc(unsigned long long nFlags) : dwFlags(nFlags) {}
};

extern const int gnHydraOffsetX[3];   // 0x0000000141D3D9F0
extern const int gnHydraOffsetY[3];   // 0x0000000141D3DA00

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int D2GAME_GetSummonIdFromSkill(D2UnitStrc* pUnit, int bFromMonster, int nSkillId, int nSkillLevel, int* pSpawnMode, int* pX, int* pY);   // 0x0000000140433800
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140432B70
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
int DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
unsigned int MONSTERS_GetHirelingAct(D2UnitStrc* pUnit);   // 0x00000001403AF240
D2UnitStrc* AIGENERAL_GetAiOwner(D2UnitStrc* pUnit);   // 0x00000001404A53C0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
D2UnitStrc* sub_00000001404350E0(D2GameStrc* pGame, D2SummonArgStrc* pArgs);   // 0x00000001404350E0
void sub_0000000140433910(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bSet);   // 0x0000000140433910
int GetUnitCastId(D2UnitStrc* pUnit);   // 0x000000014034B6C0
void sub_000000014055EF80(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pPet, int nSkillId, int nSkillLevel, int nCastId, int nArg);   // 0x000000014055EF80
void sub_00000001404A2660(D2AiControlStrc* pAiControl, int nExpireFrame, int nParam1, int nParam2);   // 0x00000001404A2660
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x00000001402F4190
void SUNIT_SetAlignment(D2UnitStrc* pUnit, unsigned char nAlignment, int bSet);   // 0x000000014048E600

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

inline D2MonsterDataStrc* CMNACCESS_GetMonsterData(D2UnitStrc* pUnit)
{
#line 290 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit && UNITS_GetUnitType(pUnit) == 1);
    if (pUnit && UNITS_GetUnitType(pUnit) == 1)
    {
#line 297 "D2Common\\include\\D2Common\\CmnAccess.h"
        D2_ASSERT(pUnit->pMonsterData);
        return pUnit->pMonsterData;
    }

    return nullptr;
}

inline D2AiControlStrc* CMNACCESS_GetMonsterUnk30(D2UnitStrc* pUnit)
{
    if (!CMNACCESS_GetMonsterData(pUnit))
    {
        return nullptr;
    }

#line 302 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit->pMonsterData->pUnk30);
    return pUnit->pMonsterData->pUnk30;
}

// 0x0000000140554130
int SKILLS_SrvDo144_Hydra(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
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
#line 1469 "D2Game\\src\\Skills\\SkillSor.cpp"
        D2_ASSERT(nMonster >= 0);
        return 0;
    }

    const int nPetType = pSkillsTxtRecord->nPetType;
    if (nPetType < 0 || nPetType >= NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nPetTypeTxtRecordCount))
    {
        return 0;
    }

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
    {
        return 0;
    }

    int nX;
    int nY;
    if (!D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nX, &nY))
    {
        return 0;
    }

    pRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
    if (!pRoom || DUNGEON_IsRoomInTown(pRoom))
    {
        return 0;
    }

    if (UNITS_GetUnitType(pUnit) == 1 && MONSTERS_GetHirelingAct(pUnit))
    {
        D2UnitStrc* pOwner = AIGENERAL_GetAiOwner(pUnit);
        if (pOwner)
        {
            pUnit = pOwner;
        }
    }

    const int nExpireFrame = pGame->dwGameFrame + sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    D2SummonArgStrc summonArg(1);
    summonArg.pOwner = pUnit;
    summonArg.nAiSpecialState = 0;
    summonArg.nMonMode = nSpawnMode;
    summonArg.nPetType = nPetType;
    summonArg.nPetMax = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwPetMax, nSkillId, nSkillLevel);

    int nResult = 0;
    for (int i = 0; i < 3; ++i)
    {
        summonArg.nHcIdx = nMonster + i;
        summonArg.nX = nX + gnHydraOffsetX[i];
        summonArg.nY = nY + gnHydraOffsetY[i];
        D2UnitStrc* pPet = sub_00000001404350E0(pGame, &summonArg);
        if (pPet)
        {
            sub_0000000140433910(pPet, nSkillId, nSkillLevel, 1);
            sub_000000014055EF80(pGame, pUnit, pPet, nSkillId, nSkillLevel, GetUnitCastId(pUnit), 0);
            nResult = 1;
            D2AiControlStrc* pAiControl = CMNACCESS_GetMonsterUnk30(pPet);
            if (pAiControl)
            {
                sub_00000001404A2660(pAiControl, nExpireFrame, -666, -666);
            }

            if (UNITS_GetUnitType(pUnit) == 1)
            {
                SUNIT_SetAlignment(pPet, STATLIST_GetUnitAlignment(pUnit), 1);
            }
        }
    }

    return nResult;
}
