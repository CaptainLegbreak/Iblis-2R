#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2QuestControlStrc;
struct D2GameStrc
{
    char unk0x0000[0x21D8];
    D2QuestControlStrc* pQuestControl;      // 0x21D8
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
    char unk0x08[0x30];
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
inline int UNITS_GetUnitType(const D2UnitStrc* pUnit)
{
    int nUnitType = 6;
    if (pUnit)
        nUnitType = pUnit->dwUnitType;
    return nUnitType;
}

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    unsigned int nUnitId = -1;
    if (pUnit)
        nUnitId = pUnit->dwUnitId;
    return nUnitId;
}

struct ModeChange
{
    int nMode;                              // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* target;                     // 0x10
    int nX;                                 // 0x18
    int y;                                  // 0x1C
    void* pReserved20;                      // 0x20
    void* pReserved28;                      // 0x28
};
void sub_00000001403E5120(D2UnitStrc* pUnit, int nMode, ModeChange* pModeChange);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pModeChange, int bSet);   // 0x00000001403E4A40

__forceinline void AITACTICS_ChangeModeAndTargetCoordinates(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, int nX, int nY)
{
    ModeChange tModeChange;
    sub_00000001403E5120(pUnit, nMode, &tModeChange);
    tModeChange.nX = nX;
    tModeChange.y = nY;
    sub_00000001403E4A40(pGame, &tModeChange, 1);
}

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
#pragma pack(push, 1)
struct D2QuestDataStrc
{
    int id;                           // 0x000
    char unk0x004[0x1C];
    bool bPosition;                         // 0x020
    char unk0x021[0x1];
    bool bBossKilled;                           // 0x022
    char unk0x023[0x1];
    D2CoordStrc tPosition;                  // 0x024
    bool bPlayersTold;                      // 0x02C
    bool b2D;                            // 0x02D
    char unk0x02E[0x2];
    int nLeaderGUID;                       // 0x030
    char unk0x034[0x2DC];
    D2QuestDataStrc* next;                // 0x310
};
#pragma pack(pop)
struct D2QuestControlStrc
{
    D2QuestDataStrc* pFirst;           // 0x00
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x8];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x8];
    int nTargetDistance;                    // 0x20
};
int sub_0000000140282D80(D2UnitStrc* pUnit, int nX, int nY, int nMask);   // 0x0000000140282D80
unsigned int sub_0000000140413400(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413400
void sub_000000014042C5B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x000000014042C5B0
void sub_000000014042CA70(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY);   // 0x000000014042CA70
bool sub_0000000140440E00(D2GameStrc* pGame, D2QuestDataStrc* pEvent);   // 0x0000000140440E00
typedef bool (*QuestTimer)(D2GameStrc* pGame, D2QuestDataStrc* pQuest);
void QUESTS_CreateTimer(D2QuestDataStrc* pQuest, QuestTimer pfnTimer, int nTicks);   // 0x00000001403669E0

inline D2PathInfoStrc* MONSTERS_GetPathInfo(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) != 1)
        return nullptr;
    return pUnit->pMonsterData ? pUnit->pMonsterData->pPathInfo : nullptr;
}

inline void SUNIT_SetFlagEx(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit)
        pUnit->dwFlagEx |= nFlag;
}

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int id)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuest = pGame->pQuestControl->pFirst; pQuest; pQuest = pQuest->next)
    {
        if (pQuest->id == id)
            return pQuest;
    }
    return nullptr;
}

__forceinline void QUESTS_StartPortalTimer(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    SUNIT_SetFlagEx(pUnit, 0x20000);
    AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 0, 0, 0);
    D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pGame, 28);
    if (pQuest && !pQuest->bPlayersTold && !pQuest->b2D)
    {
        pQuest->b2D = true;
        pQuest->nLeaderGUID = UNITS_GetUnitId(pUnit);
        QUESTS_CreateTimer(pQuest, sub_0000000140440E00, 2);
    }
}

// Leads the unit to the quest's place once a player is near, and starts the timer for its portals (0x140440E00) when it is there or
// after three tries.
// 0x00000001404886A0
void sub_00000001404886A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    const int nTargetDistance = pAiTickParam->nTargetDistance;
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pGame, 28);
    if (!pQuest || !pQuest->bPosition)
    {
        sub_000000014042C5B0(pGame, pUnit, 10);
        return;
    }
    D2CoordStrc tPosition = pQuest->tPosition;
    if (!pQuest->bBossKilled)
    {
        pQuest->bBossKilled = true;
        tPosition.nY -= 20;
        if (sub_0000000140282D80(pUnit, tPosition.nX, tPosition.nY, 0x3C01))
        {
            tPosition.nY += 9;
            if (sub_0000000140282D80(pUnit, tPosition.nX, tPosition.nY, 0x3C01))
            {
                tPosition.nX += 2;
                if (sub_0000000140282D80(pUnit, tPosition.nX, tPosition.nY, 0x3C01))
                {
                    tPosition.nX -= 4;
                    if (sub_0000000140282D80(pUnit, tPosition.nX, tPosition.nY, 0x3C01))
                    {
                        tPosition = pQuest->tPosition;
                        tPosition.nY -= 8;
                        if (sub_0000000140282D80(pUnit, tPosition.nX, tPosition.nY, 0x3C01))
                            tPosition.nY += 5;
                    }
                }
            }
        }
        pQuest->tPosition = tPosition;
    }
    if (!pAiControl->dwAiParam[0])
    {
        pAiControl->dwAiParam[0] = 1;
        pAiControl->dwAiParam[1] = 0;
        pAiControl->dwAiParam[2] = 0;
    }
    if (!pTarget)
    {
        sub_000000014042C5B0(pGame, pUnit, 10);
        return;
    }
    if (nTargetDistance < 20)
    {
        if (pAiControl->dwAiParam[0] == 1)
        {
            sub_000000014042CA70(pGame, pUnit, tPosition.nX, tPosition.nY);
            pAiControl->dwAiParam[0] = 2;
            return;
        }
        if (pAiControl->dwAiParam[0] == 2)
        {
            if (sub_0000000140413400(pUnit, tPosition.nX, tPosition.nY) < 2)
            {
                QUESTS_StartPortalTimer(pGame, pUnit);
                return;
            }
            if (pAiControl->dwAiParam[1] < 3)
            {
                ++pAiControl->dwAiParam[1];
                MONSTERS_GetPathInfo(pUnit)->nField20 = 7;
                sub_000000014042CA70(pGame, pUnit, tPosition.nX, tPosition.nY);
                return;
            }
            QUESTS_StartPortalTimer(pGame, pUnit);
            return;
        }
    }
    sub_000000014042C5B0(pGame, pUnit, 40);
}
