#include "D2Assert.h"
#include <string.h>

// The callee's own verified body: with it the compiler knows that the ratio it fills is never overrun.
namespace n14035F3C0
{

struct D2UnitStrc;
struct Level
{
    char p000[0x1F8];
    int id;                                 // 0x1F8
};
struct RoomData
{
    char p00[0x90];
    Level* level;                           // 0x90
};
struct D2ActiveRoomStrc
{
    char p00[0x18];
    RoomData* data;                         // 0x18
};
struct D2MonStatsTxt
{
    char p00[0x87];
    bool bNoRatio;                          // 0x87
};
struct D2MonsterDataStrc
{
    D2MonStatsTxt* pMonStatsTxt;            // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char p004[0xC];
    D2MonsterDataStrc* pMonsterData;        // 0x010
};
struct D2MonRegDataStrc
{
    char p000[0x2E8];
    bool bDesecrated;                       // 0x2E8
    char p2E9[0x13];
    int nPlayers;                           // 0x2FC
};
struct DesecratedLevel
{
    int nLevelId;                           // 0x00
    char p04[0xC];
};
struct D2GameStrc
{
    char p0000[0x101];
    unsigned char nGameType;                // 0x101
    char p0102[2];
    unsigned char nSlot;                    // 0x104
    char p0105[1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p0107[0xC9];
    D2MonRegDataStrc* pMonReg[0xACA];       // 0x1D0
    DesecratedLevel* pLevels;               // 0x5820
    unsigned long long nLevels;             // 0x5828
};
struct D2DifficultyLevelsTxt
{
    char p00[0xC];
    int nMonsterSkillBonus;                 // 0x0C
    char p10[0x74];
};
struct D2DataTablesStrc
{
    char p0000[0x14F8];
    D2DifficultyLevelsTxt* pDifficultyLevelsTxt;  // 0x14F8
    int nDifficultyLevelsTxtRecordCount;    // 0x1500
};
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

// The scaling of a monster for the number of players.
struct D2DifficultyRatioStrc
{
    int nHitPoints;                         // 0x00
    int nExperience;                        // 0x04
    int nSkillBonus;                        // 0x08
    int nDifficulty;                        // 0x0C
    int nPlayers;                           // 0x10
};
struct Style_140377340
{
    unsigned char nFirst;                   // 0x00
    unsigned char nSecond;                  // 0x01
    int nValue;                             // 0x04
    unsigned char nThird;                   // 0x08
};

struct Block_140377340
{
    Style_140377340 tStyle;                 // 0x00
    int aRest[11];                          // 0x0C
};

struct OwnStyleData_140377340
{
    char unk0x00[0x70];
    unsigned char nFlags;                   // 0x70
    char unk0x71[7];
    Block_140377340 tBlock;                 // 0x78
};

struct GameStyle_140377340
{
    char unk0x000[0x101];
    unsigned char nThird;                   // 0x101
    char unk0x102[2];
    unsigned char nFirst;                   // 0x104
    char unk0x105;
    unsigned char nSecond;                  // 0x106
    char unk0x107;
    int nValue;                             // 0x108
};

extern int g_0000000141DEE974;   // 0x0000000141DEE974
const int gnRatios[9] = { 0, 0, 50, 100, 150, 200, 250, 300, 350 };   // 0x0000000141646180
const int gnExperienceRatios[9] = { 0, 0, 50, 100, 150, 200, 250, 300, 350 };   // 0x0000000141646180

bool sub_0000000140250240(D2UnitStrc* pUnit);   // 0x0000000140250240
// iblis: differs the same object under the type this unit uses
void sub_000000014032D800(D2GameStrc* pGame, void (*pfnCallback)(D2GameStrc*, D2UnitStrc*, void*), void* pArg);   // 0x000000014032D800
void sub_00000001402C7260(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pCount);   // 0x00000001402C7260
// iblis: differs the same object under the type this unit uses

// The game's difficulty, act and version, or a monster's own when its data has flag 4 set (0x140377340 in 95032).
__forceinline Style_140377340 GetStyle(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    GameStyle_140377340* pDefaults = reinterpret_cast<GameStyle_140377340*>(pGame);
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    
    tStyle.nThird = pDefaults->nThird;
    tStyle.nValue = pDefaults->nValue;
    if (pUnit && pUnit->dwUnitType == 1)
    {
        OwnStyleData_140377340* pData = *reinterpret_cast<OwnStyleData_140377340**>(reinterpret_cast<char*>(pUnit) + 0x10);
        if (pData && (pData->nFlags & 4))
        {
            Block_140377340 tBlock = pData->tBlock;
            tStyle = tBlock.tStyle;
        }
    }
    return tStyle;
}

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    (nVersion >= 1 && nVersion <= 3) || (FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0);
    return g_aDataTables[nVersion].pDataTables;
}
inline D2DifficultyLevelsTxt* DATATBLS_GetDifficultyLevelsTxtRecord(unsigned char nVersion, int nSlot)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    nSlot = nSlot > 0 ? nSlot : 0;
    const int nMax = pDataTables->nDifficultyLevelsTxtRecordCount - 1;
    nSlot = nSlot < nMax ? nSlot : nMax;
    return &pDataTables->pDifficultyLevelsTxt[nSlot];
}
inline int UNITS_GetUnitType(D2UnitStrc* pUnit) { return pUnit ? pUnit->dwUnitType : 6; }
inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->level->id;
}
inline D2MonStatsTxt* MONSTERS_GetMonStatsTxt(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 1)
        return nullptr;
    if (!pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pMonStatsTxt;
}
__forceinline int GAME_GetPlayerCount(D2GameStrc* pGame)
{
    int nPlayers = 0;
    sub_000000014032D800(pGame, sub_00000001402C7260, &nPlayers);
    switch (pGame->nGameType)
    {
    case 1:
    case 2:
    case 3:
        if (g_0000000141DEE974 > nPlayers)
            return g_0000000141DEE974;
        break;
    }
    return nPlayers;
}
inline bool ANY_Of(DesecratedLevel* pFirst, DesecratedLevel* pLast, int nLevelId)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->nLevelId == nLevelId)
            return true;
    }
    return false;
}
inline bool GAME_IsLevelDesecrated(D2GameStrc* pGame, int nLevelId)
{
    D2MonRegDataStrc* pRegion = pGame->pMonReg[nLevelId];
    if (!pRegion)
        return false;
    bool bInArray = ANY_Of(pGame->pLevels, pGame->pLevels + pGame->nLevels, nLevelId);
    bool bRegion = pRegion->bDesecrated;
    if (bInArray != bRegion)
        return false;
    return bInArray;
}
inline int GAME_GetDesecratedPlayerCount(D2GameStrc* pGame, int nLevelId)
{
    if (GAME_IsLevelDesecrated(pGame, nLevelId))
    {
        D2MonRegDataStrc* pRegion = pGame->pMonReg[nLevelId];
        return pRegion->nPlayers;
    }
    else
        return GAME_GetPlayerCount(pGame);
}
inline const int& MaxOf(const int& a, const int& b) { return a > b ? a : b; }
inline int GetHitPointRatio(int nPlayers)
{
    if (nPlayers < 9)
        return gnRatios[nPlayers];
    else
        return gnRatios[8] + (nPlayers - 9) * 50;
}
inline int GetExperienceRatio(int nPlayers)
{
    if (nPlayers < 9)
        return gnExperienceRatios[nPlayers];
    else
        return gnExperienceRatios[8] + (nPlayers - 9) * 10;
}

// How much a monster gains from the number of players and the difficulty.
// 0x000000014035F3C0
__declspec(noinline) void sub_000000014035F3C0(D2GameStrc* pGame, D2DifficultyRatioStrc* pRatio, D2ActiveRoomStrc* pRoom, D2UnitStrc* pUnit)
{
    if (!pRatio)
        return;
    memset(pRatio, 0, sizeof(*pRatio));
    if (!pUnit || UNITS_GetUnitType(pUnit) != 1)
        return;
    D2MonStatsTxt* pTxt = MONSTERS_GetMonStatsTxt(pUnit);
    if (!pTxt)
        return;
    if (!pTxt->bNoRatio)
    {
        int nPlayers = GAME_GetPlayerCount(pGame);
        if (sub_0000000140250240(pUnit))
        {
            int nDesecrated = GAME_GetDesecratedPlayerCount(pGame, DUNGEON_GetLevelIdFromRoom(pRoom));
            nPlayers = MaxOf(nPlayers, nDesecrated);
        }
        nPlayers = nPlayers < 1 ? 1 : nPlayers;
        pRatio->nHitPoints = GetHitPointRatio(nPlayers);
        pRatio->nExperience = GetExperienceRatio(nPlayers);
        pRatio->nPlayers = nPlayers;
    }
    else
        pRatio->nPlayers = 1;
    Style_140377340 tStyle = GetStyle(pGame, pUnit);
    unsigned char nDifficulty = tStyle.nFirst;
    if (nDifficulty >= 3)
        nDifficulty = 2;
    D2DifficultyLevelsTxt* pLevels = DATATBLS_GetDifficultyLevelsTxtRecord(pGame->nItemsTxtVersion, nDifficulty);
    pRatio->nSkillBonus = pLevels->nMonsterSkillBonus;
    pRatio->nDifficulty = nDifficulty;
}
}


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

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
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
    char unk0x90[0x94];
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
    char unk0xAE[0x116];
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

__forceinline int UNITS_GetXPosition(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

__forceinline int UNITS_GetYPosition(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

__forceinline void EVENT_DeleteEvents(D2GameStrc* pGame, D2UnitStrc* pUnit, int type)
{
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
    {
        pNext = pEvent->pNextUnitEvent;
        if (pEvent->type == type)
            sub_00000001402EB5B0(pGame, pEvent);
    }
}

inline void SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int type, int nFrame)
{
    EVENT_SetEvent(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), type, nFrame, 0, 0, 0);
}

inline void AI_SetParam(D2AiTickParamStrc* pAiTickParam, int nParam, int nValue)
{
    pAiTickParam->pAiControl->dwAiParam[nParam] = nValue;
}

__forceinline bool DUNGEON_IsTownLevelId(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    default:
        return false;
    }
}

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    return pRoom ? pRoom->data->pLevel->nLevelId : 0;
}

__forceinline bool DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return false;
    return DUNGEON_IsTownLevelId(pRoom->data->pLevel->nLevelId);
}

inline int UNITS_GetUnitId(const D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitId : -1;
}

__forceinline bool UNITS_IsInTown(D2UnitStrc* pUnit)
{
    return DUNGEON_IsRoomInTown(UNITS_GetRoom(pUnit));
}

__forceinline void AITACTICS_TeleportToUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2MonStatsTxt* pMonStatsTxt, D2UnitStrc* pTarget)
{
    AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkill2Mode, pMonStatsTxt->nSkill2, nullptr, UNITS_GetXPosition(pTarget), UNITS_GetYPosition(pTarget), 0);
}

D2UnitStrc* SKILLS_FindUseableCorpse(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nRange);   // 0x000000014041ACA0
int UNITS_IsInMeleeRange(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x000000014023C6E0

__forceinline int STATES_CheckState(const D2UnitStrc* pUnit, int nState)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState >= DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nStatesTxtRecordCount)
        return 0;
    if (!pUnit->stats)
        return 0;
    if (pUnit->stats->dwFlags >= 0)
        return 0;
    return pUnit->stats->aStates[nState >> 5] & (1 << (nState & 31));
}

inline D2AiControlStrc* MONSTERS_GetAiControl(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pAiControl;
    return nullptr;
}

inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    D2AiControlStrc* pAiControl = MONSTERS_GetAiControl(pUnit);
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_000000014032BC80(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppUnit = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (ppUnit)
    {
        for (D2UnitStrc* pUnit = *ppUnit; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->dwUnitId == nUnitId)
                return pUnit;
        }
    }
    return nullptr;
}

inline int MONSTERS_GetRunVelocityBonus(const D2MonStatsTxt* pMonStatsTxt)
{
    int nBonus = 100;
    if (pMonStatsTxt->nVelocity > 0)
        nBonus = 100 * pMonStatsTxt->nRun / pMonStatsTxt->nVelocity - 100;
    return nBonus;
}

inline D2PathInfoStrc* MONSTERS_GetPathInfo(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pPathInfo;
    return nullptr;
}

inline void AITACTICS_SetVelocity(D2UnitStrc* pUnit, int nVelocity)
{
    D2PathInfoStrc* pPathInfo = MONSTERS_GetPathInfo(pUnit);
    if (nVelocity)
        pPathInfo->nVelocity = nVelocity;
}


D2UnitStrc* AIUTIL_SelectAiTargetWithCollisionCheck(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pDistance, int* pCombat);   // 0x00000001403BCF90
int sub_000000014023BF10(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMask);   // 0x000000014023BF10

inline void AITACTICS_SetAiParam(D2UnitStrc* pUnit, int nParam, int nValue, unsigned char nArg)
{
    D2PathInfoStrc* pPathInfo = MONSTERS_GetPathInfo(pUnit);
    if (nParam)
        pPathInfo->nField20 = nParam;
    if (nValue)
        pPathInfo->nVelocity = nValue;
    if (nArg)
        pPathInfo->nMaxDistance = nArg;
}
__forceinline int AITACTICS_WalkToTargetWithRandomPathType(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nNewDistance, int bDeleteEvent)
{
    int nPathType = 6;
    if (SEED_RollLimited(&pUnit->pSeed, 256) < 128)
        nPathType = 5;
    AITACTICS_SetAiParam(pUnit, nPathType, 0, nNewDistance);
    return AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 2, 0, 0, 1, bDeleteEvent ? 4 : 0);
}
void sub_00000001403D52B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nMaxDistance);   // 0x00000001403D52B0
inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

// Keeps a caster at a distance from its target that shrinks with the difficulty, and lets it attack, close in or wait by its chances.
// 0x000000014044B090
void sub_000000014044B090(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const int nTargetDistance = pAiTickParam->nTargetDistance;
    const int bCombat = pAiTickParam->bCombat;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2SeedStrc* pSeed = UNITS_GetSeed(pUnit);
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    n14035F3C0::D2DifficultyRatioStrc tRatio;
    n14035F3C0::sub_000000014035F3C0(reinterpret_cast<n14035F3C0::D2GameStrc*>(pGame), &tRatio, reinterpret_cast<n14035F3C0::D2ActiveRoomStrc*>(UNITS_GetRoom(pUnit)), reinterpret_cast<n14035F3C0::D2UnitStrc*>(pUnit));
    if (nTargetDistance > 20 - 3 * tRatio.nDifficulty)
    {
        AITACTICS_SetAiParam(pUnit, 13, pMonStatsTxt->nAiParam4[nDifficulty], 0);
        AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 15, 0, 0, 3, 0);
        return;
    }
    if (bCombat)
    {
        if (SEED_RollLimited(pSeed, 100) < pMonStatsTxt->nAiParam3[nDifficulty])
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
    }
    else if (SEED_RollLimited(pSeed, 100) < pMonStatsTxt->nAiParam1[nDifficulty])
    {
        if (SEED_RollLimited(pSeed, 100) < pMonStatsTxt->nAiParam5[nDifficulty])
        {
            AITACTICS_SetAiParam(pUnit, 13, pMonStatsTxt->nAiParam4[nDifficulty], 0);
            AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 15, 0, 0, 3, 0);
        }
        else
            AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 2, 0, 0, 1, 7);
        return;
    }
    sub_00000001403D47E0(pGame, pUnit, pMonStatsTxt->nAiParam2[nDifficulty]);
}
