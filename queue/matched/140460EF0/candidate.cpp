#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
    char unk0x174[0x20BC];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    char unk0x20[0xAD0];
    unsigned int aStates[8];            // 0xAF0
};
struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStatesTxtRecordCount;              // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
    int nVelocity;                          // 0x24
    unsigned char nMaxDistance;                   // 0x28
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x28];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2SkillsTxtId
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxtId* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char unk0x10[0x30];
    int nSkillLevel;                        // 0x40
    char unk0x44[0x8];
    int nOwnerGUID;                         // 0x4C
    char unk0x50[0x4];
    int nCharges;                           // 0x54
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x58];
    int nOwnerType;                     // 0x0E8
    int nOwnerId;                       // 0x0EC
    char unk0xF0[0x10];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x8];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x5D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};

__forceinline unsigned int SEED_Roll(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = (unsigned long long)pSeed->nLowSeed * 0x6AC690C5 + (unsigned long long)pSeed->nHighSeed;
    pSeed->nHighSeed = *(unsigned int*)((char*)&nSeed + 4);
    pSeed->nLowSeed = *(unsigned int*)((char*)&nSeed + 0);
    return pSeed->nLowSeed;
}
__forceinline int SEED_RollLimited(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if (((unsigned int)nMax - 1) & nMax)
        return SEED_Roll(pSeed) % nMax;
    return SEED_Roll(pSeed) & (nMax - 1);
}
inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}
struct ModeChange
{
    int nMode;                              // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* target;                     // 0x10
    int nX;                                 // 0x18
    int nY;                                 // 0x1C
    void* pReserved20;                      // 0x20
    void* pReserved28;                      // 0x28
};
void sub_000000014038CB80(D2UnitStrc* pUnit, int nMode, ModeChange* pModeChange);   // 0x000000014038CB80
void D2GAME_ModeChange(D2GameStrc* pGame, ModeChange* pModeChange, int bSet);   // 0x000000014038C4A0

__forceinline void AITACTICS_ChangeModeAndTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTarget)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nMode, &tModeChange);
    tModeChange.target = pTarget;
    D2GAME_ModeChange(pGame, &tModeChange, 1);
}

struct D2MonStatsTxt
{
    char unk0x00[0x68];
    short nVelocity;                        // 0x68
    short nRun;                             // 0x6A
    char unk0x6C[0x24];
    short nAiParam1[3];                     // 0x90
    short nAiParam2[3];                     // 0x96
    short nAiParam3[3];                     // 0x9C
    short nAiParam4[3];                     // 0xA2
    short nAiParam5[3];                     // 0xA8
    short nAiParam6[3];                     // 0xAE
    short nAiParam7[3];                     // 0xB4
    char unk0xBA[0x10A];
    short nSkill1;                          // 0x1C4
    short nSkill2;                          // 0x1C6
    char unk0x1C8[0xC];
    unsigned char nSkill1Mode;              // 0x1D4
    unsigned char nSkill2Mode;              // 0x1D5
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x8];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x8];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    char unk0x30[0x8];
    unsigned char nDifficulty;              // 0x38
};
// The callee's own verified body, so that the registers it leaves alone are known to the caller.
// 0x000000014032BC10
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
int sub_00000001403BACE0(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001403BACE0
int AIUTIL_HasClearApproachToTarget(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001403BB0D0
// iblis: differs the same object under the type this unit uses
D2UnitStrc* AIUTIL_FindAiTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pTargetArgs, int* pDistance, void* pSearchArgs, unsigned char nFlags);   // 0x00000001403BC8A0
int sub_00000001403D44E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, unsigned long long pTarget);   // 0x00000001403D44E0
void sub_00000001403D47E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x00000001403D47E0
void sub_00000001403D48B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDelay);   // 0x00000001403D48B0
int AITACTICS_MoveToTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x00000001403D4A30
// iblis: differs the image moves the third argument as a 64-bit pointer here; the units that declare it int pass a constant 0
int sub_0000000140464BF0(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nArg4, int nArg5, int nVelocity, unsigned char nArg7);   // 0x0000000140464BF0

struct UnitEvent
{
    unsigned char type;                    // 0x00
    char unk0x01[0x37];
    UnitEvent* pNextUnitEvent;              // 0x38
};
struct D2LevelRecordStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2LevelRecordStrc* pLevel;              // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;              // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402818C0
void sub_00000001402EB5B0(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x00000001402EB5B0
struct Game;
struct Unit;
void EVENT_SetEvent(Game* pGame, Unit* pUnit, int type, unsigned int nFrame, int nParam, int nExtra, int nFlags);   // 0x00000001402EC310
int AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkill, D2UnitStrc* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
int AITACTICS_WalkCloseToUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMaxDistance);   // 0x00000001403D5110
int sub_00000001403D5850(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nPathType, int nMove, int nDirection);   // 0x00000001403D5850
int sub_00000001404656A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2UnitStrc* pOwner, int bCombat, int nUnused, int nArg7, int nArg8);   // 0x00000001404656A0

D2UnitStrc* SKILLS_FindUseableCorpse(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nMaxDistance);   // 0x000000014041ACA0
int UNITS_IsInMeleeRange(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x000000014023C6E0


D2UnitStrc* AIUTIL_SelectAiTargetWithCollisionCheck(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pDistance, int* pCombat);   // 0x00000001403BCF90
int sub_000000014023BF10(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMask);   // 0x000000014023BF10

void sub_00000001403D52B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nMaxDistance);   // 0x00000001403D52B0
struct D2AiFindArgsStrc
{
    char unk0x00[0x20];
    int nMaxDistance;                             // 0x20
    char unk0x24[0x44];
};
D2UnitStrc* sub_00000001403BC5D0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pContext, void* pfnCallback, int nFlag);   // 0x00000001403BC5D0
// iblis: differs the unit that was found comes back in rax and is used here
D2UnitStrc* sub_0000000140460A00(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2AiFindArgsStrc* pContext);   // 0x0000000140460A00
void sub_0000000140460BD0(D2UnitStrc* pFound, D2UnitStrc* pUnit);   // 0x0000000140460BD0
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x000000014020F240
struct D2SkillsTxt
{
    char unk0x00[0x1C8];
    int nParam1C8;                          // 0x1C8
};
D2SkillsTxt* sub_0000000140067390(unsigned char nVersion, int nSkillId);   // 0x0000000140067390
// iblis: differs the same object, seen through the types this unit names

inline D2UnitStrc* GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}
inline bool MONSTERS_IsDead(const D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1)
        return false;
    return pUnit->mode == 0 || pUnit->mode == 12;
}
inline int GetReach(unsigned char nVersion, int nSkillId)
{
    D2SkillsTxt* pSkillsTxt = sub_0000000140067390(nVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    return pSkillsTxt->nParam1C8;
}
inline void PATH_SetParams(D2PathInfoStrc* pPathInfo, int nParam, int nVelocity, unsigned char nArg)
{
    if (nParam)
        pPathInfo->nField20 = nParam;
    if (nVelocity)
        pPathInfo->nVelocity = nVelocity;
    if (nArg)
        pPathInfo->nMaxDistance = nArg;
}
inline D2PathInfoStrc* G(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1)
        return nullptr;
    D2MonsterDataStrc* pData = pUnit->pMonsterData;
    return pData ? pData->pPathInfo : nullptr;

}

// A leader's turn: it takes on a follower that is near, casts its skill by its chances, and otherwise goes for its target.
// 0x0000000140460EF0
void sub_0000000140460EF0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const int nTargetDistance = pAiTickParam->nTargetDistance;
    const int bCombat = pAiTickParam->bCombat;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2SeedStrc* pSeed = UNITS_GetSeed(pUnit);
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    D2UnitStrc* pOwner = GetOwner(pGame, pUnit);
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    if (MONSTERS_IsDead(pUnit))
        return;
    if (!pOwner && !STATLIST_GetUnitAlignment(pUnit))
    {
        D2AiFindArgsStrc tSearch;
        tSearch.nMaxDistance = pMonStatsTxt->nAiParam1[nDifficulty] * pMonStatsTxt->nAiParam1[nDifficulty];
        D2UnitStrc* pFound = sub_00000001403BC5D0(pGame, pUnit, &tSearch, &sub_0000000140460A00, 1);
        if (pFound)
            sub_0000000140460BD0(pFound, pUnit);
    }
    if (bCombat)
    {
        if (pMonStatsTxt->nSkill1 >= 0 && SEED_RollLimited(pSeed, 100) < pMonStatsTxt->nAiParam3[nDifficulty])
        {
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkill1Mode, pMonStatsTxt->nSkill1, nullptr, 0, 0, 0);
            return;
        }
        if (SEED_RollLimited(pSeed, 100) < pMonStatsTxt->nAiParam2[nDifficulty])
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        sub_00000001403D47E0(pGame, pUnit, pMonStatsTxt->nAiParam4[nDifficulty]);
        return;
    }
    if (pMonStatsTxt->nSkill1 >= 0 && nTargetDistance < GetReach(pGame->nItemsTxtVersion, pMonStatsTxt->nSkill1) && SEED_RollLimited(pSeed, 100) < pMonStatsTxt->nAiParam5[nDifficulty])
    {
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkill1Mode, pMonStatsTxt->nSkill1, nullptr, 0, 0, 0);
        return;
    }
    if (AIUTIL_HasClearApproachToTarget(pUnit, pTarget) && SEED_RollLimited(pSeed, 100) < pMonStatsTxt->nAiParam6[nDifficulty])
    {
        const int nVelocity = (pMonStatsTxt->nAiParam7[nDifficulty] > 0 ? pMonStatsTxt->nAiParam7[nDifficulty] : 0) < 127 ? (pMonStatsTxt->nAiParam7[nDifficulty] > 0 ? pMonStatsTxt->nAiParam7[nDifficulty] : 0) : 127;
        PATH_SetParams(G(pUnit), 0, nVelocity, 0);
        sub_00000001403D5850(pGame, pUnit, pTarget, 2, 12, 0);
        return;
    }
    sub_00000001403D5850(pGame, pUnit, pTarget, 2, 12, 0);
}
