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
};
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
    int dwAnimMode;                         // 0x00C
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
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2MonStatsTxt
{
    char unk0x000[0x90];
    short nAiParam1[3];                     // 0x090
    short nAiParam2[3];                     // 0x096
    short nAiParam3[3];                     // 0x09C
    short nAiParam4[3];                     // 0x0A2
    short nAiParam5[3];                     // 0x0A8
    char unk0x0AE[0x116];
    short nSkill1;                          // 0x1C4
    char unk0x1C6[0xE];
    unsigned char nSkill1Mode;                 // 0x1D4
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x20];
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    char unk0x30[0x8];
    unsigned char nDifficulty;              // 0x3C
};
struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStatesTxtRecordCount;              // 0x2D0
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

D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402818C0
// noalias: the image keeps what this wrote to the caller's locals in registers across the later calls
__declspec(noalias) D2UnitStrc* sub_00000001403BCF90(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pDistance, int* pCombat);   // 0x00000001403BCF90
int AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkill, D2UnitStrc* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
void sub_00000001403D47E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x00000001403D47E0
int AITACTICS_MoveToTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bFlag, short nPathType);   // 0x00000001403D4A30
// iblis: differs the image moves the third argument as a 64-bit pointer here; the units that declare it int pass a constant 0
int sub_00000001403D4F30(void* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nSteps, int nFlag);   // 0x00000001403D4F30
int sub_0000000140464BF0(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nMode, int nArg5, int nArg6, unsigned char nArg7);   // 0x0000000140464BF0
int sub_00000001404656A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2UnitStrc* pOwner, int bCombat, int nUnused, int nArg7, int nArg8);   // 0x00000001404656A0

struct StatList;
struct StatRecord;
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return false;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    if (nState >= DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nStatesTxtRecordCount)
        return false;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return false;
    if (pStatList->dwFlags >= 0)
        return false;
    return (reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStatList) + 0xAF0)[nState >> 5] & (1u << (nState & 31))) != 0;
}

struct D2LevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0

inline bool DUNGEON_IsTownLevel(int nLevelId)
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

inline bool UNITS_IsInTown(D2UnitStrc* pUnit)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return false;
    return DUNGEON_IsTownLevel(pRoom->data->pLevel->nLevelId);
}

inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return nullptr;
    D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_000000014032BC80(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}

// A minion that keeps near its owner (0x140464BF0, 0x1404B10C0) and otherwise fights the nearest target.
// 0x0000000140441740
void sub_0000000140441740(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
    int bCombat = 0;
    int nDistance = 0;
    if (!pOwner)
    {
        sub_00000001403D47E0(pGame, pUnit, 25);
        return;
    }
    if (UNITS_GetDistanceToOtherUnit(pUnit, pOwner) >= pMonStatsTxt->nAiParam5[nDifficulty] && sub_0000000140464BF0(pGame, pOwner, pUnit, 3, 0, 0, 6))
        return;
    if (UNITS_IsInTown(pUnit))
    {
        // the value of the sixth argument isn't known: the callee never reads it
        if (!sub_00000001404656A0(pGame, pUnit, nullptr, pOwner, 0, 0, 0, 6))
            sub_00000001403D47E0(pGame, pUnit, pMonStatsTxt->nAiParam3[nDifficulty]);
        return;
    }
    D2UnitStrc* pTarget = sub_00000001403BCF90(pGame, pUnit, &nDistance, &bCombat);
    const int bInReach = bCombat;
    if (nDistance >= pMonStatsTxt->nAiParam2[nDifficulty])
        pTarget = nullptr;
    if (sub_00000001404656A0(pGame, pUnit, pTarget, pOwner, bInReach, 0, 0, 6))
        return;
    if (pTarget)
    {
        if (STATES_CheckState(pTarget, 2) || STATLIST_UnitGetStatValue(pTarget, 45, 0) == 100)
        {
            sub_00000001403D4F30(pGame, pUnit, pTarget, pMonStatsTxt->nAiParam4[nDifficulty], 0);
            return;
        }
        if (bInReach)
        {
            const short nSkill = pMonStatsTxt->nSkill1;
            if (nSkill >= 0 && pAiControl->dwAiParam[1] + pMonStatsTxt->nAiParam1[nDifficulty] < pGame->dwGameFrame)
            {
                AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkill1Mode, nSkill, pTarget, 0, 0, 0);
                pAiControl->dwAiParam[1] = pGame->dwGameFrame;
                return;
            }
        }
        else
        {
            AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 2, 0, 0, 1, 7);
            return;
        }
    }
    sub_00000001403D47E0(pGame, pUnit, pMonStatsTxt->nAiParam3[nDifficulty]);
}
