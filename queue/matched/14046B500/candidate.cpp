#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActQuestStrc;
struct D2DynamicPathStrc;
struct D2QuestControlStrc
{
    D2ActQuestStrc* pFirst;                 // 0x00
};
struct D2GameStrc
{
    char unk0x0000[0x170];
    int frame;                              // 0x170
    char unk0x0174[0x2064];
    D2QuestControlStrc* pQuestControl;      // 0x21D8
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct AiCommand
{
    AiCommand* pNext;                       // 0x00
    char unk0x08[8];
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    int n20;                                // 0x20
};
struct D2AiControlStrc;
struct D2MonsterDataStrc
{
    char unk0x00[0x30];
    D2AiControlStrc* pAiControl;            // 0x30
};
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2UnitStrc* pClient;                     // 0xF0
    int nOwnerId;                           // 0xF8
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    union
    {
        D2MonsterDataStrc* pMonsterData;    // 0x010
        D2PlayerDataStrc* pPlayerData;      // 0x010
    };
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[8];
    struct D2DynamicPathStrc* pPath;        // 0x038
    char unk0x40[0x70];
    unsigned char nField0xB0;               // 0x0B0
    char unk0xB1[0x1];
    unsigned short nSoundId;                // 0x0B2
    char unk0xB4[0x4];
    D2UnitStrc* pSoundSync;                 // 0x0B8
    char unk0xC0[0x64];
    unsigned int dwFlagEx;                  // 0x124
    char unk0x128[0x38];
    D2UnitStrc* pRoomNext;                  // 0x160
    char unk0x168[0x110];
    D2UnitStrc* pBoundUnit;                 // 0x2A8, on the bound object
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char unk0x08[0x38];
    unsigned int nNumRooms;                 // 0x40
    char unk0x44[0x64];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};
struct D2AiControlStrc
{
    char unk0x00[0x50];
    AiCommand* pCommands;                   // 0x50
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
};
struct D2AiTargetArgsStrc
{
    D2UnitStrc* pTarget;                    // 0x00
    char unk0x08[0x10];
    int nDistance;                          // 0x18
    char unk0x1C[0x54];
};
struct D2ClientDataStrc
{
    unsigned int dwSignature;               // 0x00
    char unk0x04[0x3C];
    void* pField0x40;                       // 0x40
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
struct Unit;
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
void sub_00000001403BC5D0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pContext, void* pfnCallback, int nFlag);   // 0x00000001403BC5D0
struct Best_1403D4440;
D2UnitStrc* sub_00000001403D4440(D2GameStrc* pGame, D2UnitStrc* pTarget, D2UnitStrc* pPlayer, Best_1403D4440* pBest);   // 0x00000001403D4440
D2UnitStrc* sub_00000001403BCF90(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pDistance, int* pCombat);   // 0x00000001403BCF90
void sub_00000001403D47E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDelay);   // 0x00000001403D47E0

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0xFFFFFFFFu;
    return pUnit->dwUnitId;
}

// Counts the players near the unit that are bound to it.
inline unsigned long long PLAYER_CountBoundTo(D2UnitStrc* pUnit)
{
    unsigned long long nCount = 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    D2_ASSERT(pRoom);
    unsigned int nNear = pRoom->nNumRooms;
    D2ActiveRoomStrc** ppNear = pRoom->ppRoomList;
    for (unsigned int i = 0; i < nNear; ++i)
    {
        D2ActiveRoomStrc* pNear = ppNear[i];
        D2_ASSERT(pNear);
        for (D2UnitStrc* p = pNear->pUnitFirst; p; p = p->pRoomNext)
        {
            if (p->dwUnitType == 0)
            {
                D2PlayerDataStrc* pData = p->pPlayerData;
                if (pData->pClient && pData->pClient->pBoundUnit == p)
                {
                    if (pData->nOwnerId == UNITS_GetUnitId(pUnit))

                        ++nCount;
                }
            }
        }
    }
    return nCount;
}

inline D2AiControlStrc* MONSTERS_GetAiControl(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    if (!pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiControl;
}
inline AiCommand* AIGENERAL_GetAiCommandFromParam(D2UnitStrc* pUnit, int nCommand)
{
    D2AiControlStrc* pAiControl = MONSTERS_GetAiControl(pUnit);
    if (!pAiControl)
        return nullptr;
    if (!pAiControl->pCommands)
        return nullptr;
    AiCommand* pCommand = pAiControl->pCommands->pNext;
    while (pCommand->nCommand != nCommand && pCommand != pAiControl->pCommands)
        pCommand = pCommand->pNext;
    return pCommand->nCommand == nCommand ? pCommand : nullptr;
}
struct D2DynamicPathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
};
struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[0x8];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nXPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nXPos;
        return 0;
    }
}
inline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nYPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nYPos;
        return 0;
    }
}
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2Quest33Strc
{
    char unk0x00[0x84];
    int n84;                                // 0x84
};
struct D2ActQuestStrc
{
    int nQuest;                             // 0x00
    char unk0x04[4];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10;
    bool bNotIntro;                         // 0x11
    char unk0x12;
    unsigned char nState;                   // 0x13
    char unk0x14[8];
    unsigned char nStatusFlags;             // 0x1C
    char unk0x1D[3];
    D2Quest33Strc tQuestDataEx;             // 0x20
    char unk0xA8[0x268];
    D2ActQuestStrc* pNext;                  // 0x310
};
struct ModeChange
{
    int mode;                               // 0x00
    D2UnitStrc* unit;                       // 0x08
    D2UnitStrc* target;                     // 0x10
    int x, y;                               // 0x18
    unsigned char direction, event;         // 0x20
    unsigned short pad22;
    int velocity;                           // 0x24
    unsigned char distance, pad29;          // 0x28
    unsigned short pad2A;
};
struct SlotState_14038CB80;
void sub_000000014038CB80(D2UnitStrc* pUnit, int nSlot, SlotState_14038CB80* pState);   // 0x000000014038CB80
void D2GAME_ModeChange(D2GameStrc* pGame, ModeChange* pChange, int nFlag);   // 0x000000014038C4A0
__forceinline void AITACTICS_ChangeModeAndTargetCoordinates(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, int nX, int nY)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nMode, (SlotState_14038CB80*)&tModeChange);
    tModeChange.x = nX;
    tModeChange.y = nY;
    D2GAME_ModeChange(pGame, &tModeChange, 1);
}
bool sub_0000000140469420(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam);   // 0x0000000140469420
int sub_000000014046B330(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014046B330
// iblis: differs the same object under the type this unit uses
unsigned int sub_00000001403BB020(D2UnitStrc* pUnit, int nX, int nY);   // 0x00000001403BB020
void sub_00000001403D4CA0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY);   // 0x00000001403D4CA0
// iblis: differs the same object under the type this unit uses
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, int (*pfnCallback)(D2GameStrc*, D2UnitStrc*, void*));   // 0x000000014032D5F0
int sub_000000014033D940(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014033D940
int sub_00000001403D03A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2CoordStrc* pCoords);   // 0x00000001403D03A0
// iblis: differs the same object under the type this unit uses
int sub_00000001403404B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2CoordStrc* pCoords);   // 0x00000001403404B0
// iblis: differs the same object under the type this unit uses
void ACT1Q4_SpawnCainPortalOutsideTown(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403D0480
// iblis: differs the same object under the type this unit uses
void sub_0000000140340590(D2GameStrc* pGame);   // 0x0000000140340590
int ACT1Q4_OpenCainPortalOutsideTown(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403D0290
int sub_0000000140340380(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140340380
typedef int (*GetCoordsFn)(D2GameStrc* pGame, D2UnitStrc* pUnit, D2CoordStrc* pCoords);
typedef void (*ArriveFn)(D2GameStrc* pGame, D2UnitStrc* pUnit);
typedef int (*CheckFn)(D2GameStrc* pGame, D2UnitStrc* pUnit);

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    int nClassId = -1;
    if (pUnit)
        nClassId = pUnit->dwClassId;
    return nClassId;
}
inline int UNITS_GetAnimMode(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->mode;
}
inline D2ActQuestStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    D2QuestControlStrc* pQuestControl = pGame->pQuestControl;
    if (!pQuestControl)
        return nullptr;
    for (D2ActQuestStrc* pQuest = pQuestControl->pFirst; pQuest; pQuest = pQuest->pNext)
    {
        if (pQuest->nQuest == nQuest)
            return pQuest;
    }
    return nullptr;
}
inline void QUESTS_ChangeState(D2ActQuestStrc* pQuestData, unsigned char nState, void* pArg, int (*pfnCallback)(D2GameStrc*, D2UnitStrc*, void*))
{
    pQuestData->nState = nState;
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, pArg, pfnCallback);
}
inline void ACT5Q3_Start(D2GameStrc* pGame)
{
    D2ActQuestStrc* pQuestData = QUESTS_GetQuestData(pGame, 33);
    if (pQuestData && pQuestData->bNotIntro && pQuestData->nState < 2)
    {
        pQuestData->nStatusFlags = 0;
        QUESTS_ChangeState(pQuestData, 2, nullptr, reinterpret_cast<int (*)(D2GameStrc*, D2UnitStrc*, void*)>(sub_000000014033D940));
    }
}
inline int ACT5Q3_IsWaiting(D2GameStrc* pGame)
{
    D2ActQuestStrc* pQuestData = QUESTS_GetQuestData(pGame, 33);
    if (!pQuestData)
        return 0;
    D2Quest33Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (!pQuestDataEx->n84)
        return 1;
    return 0;
}

// Anya and one other who walks off in the same way: walks to its place, then to the coordinates that its quest gives, and there turns to its last mode.
// 0x000000014046B500
void sub_000000014046B500(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    bool bAnya = false;
    if (UNITS_GetClassId(pUnit) == 527)
        bAnya = true;
    if (sub_000000014046B330(pGame, pUnit))
        return;
    if (bAnya)
        ACT5Q3_Start(pGame);
    if (PLAYER_CountBoundTo(pUnit))
    {
        sub_00000001403D47E0(pGame, pUnit, 40);
        return;
    }
    AiCommand* pCommand = AIGENERAL_GetAiCommandFromParam(pUnit, 3);
    if (UNITS_GetAnimMode(pUnit) == 12)
        return;
    sub_0000000140469420(pGame, pUnit, pAiTickParam);
    if (pCommand)
    {
        if (pCommand->nKind >= 2)
        {
            ++pCommand->nKind;
            GetCoordsFn pfnGetCoords = sub_00000001403D03A0;
            ArriveFn pfnArrive = ACT1Q4_SpawnCainPortalOutsideTown;
            if (bAnya)
            {
                pfnGetCoords = sub_00000001403404B0;
                pfnArrive = reinterpret_cast<ArriveFn>(sub_0000000140340590);
            }
            D2CoordStrc tCoords;
            if (pfnGetCoords(pGame, pUnit, &tCoords))
            {
                if (pCommand->nKind < 8 && sub_00000001403BB020(pUnit, tCoords.nX, tCoords.nY) > 0)
                {
                    sub_00000001403D4CA0(pGame, pUnit, tCoords.nX, tCoords.nY);
                    return;
                }
                pfnArrive(pGame, pUnit);
                STATLIST_SetUnitStat(pUnit, 6, 0, 0);
                const int nY = CLIENTS_GetUnitY(pUnit);
                const int nX = CLIENTS_GetUnitX(pUnit);
                AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 12, nX, nY);
                return;
            }
            sub_00000001403D47E0(pGame, pUnit, 20);
            return;
        }
        const int nDistance = sub_00000001403BB020(pUnit, pCommand->nTargetType, pCommand->y);
        if (nDistance <= 1 || pCommand->n20 > 5)
        {
            if (pCommand->nKind == 1)
            {
                CheckFn pfnCheck = ACT1Q4_OpenCainPortalOutsideTown;
                if (bAnya)
                    pfnCheck = sub_0000000140340380;
                if (!pfnCheck(pGame, pUnit))
                {
                    pCommand->nKind = 1;
                    pCommand->n20 = 1;
                }
                else
                    pCommand->nKind = 2;
                sub_00000001403D47E0(pGame, pUnit, 20);
            }
            else
                sub_00000001403D47E0(pGame, pUnit, 20);
            return;
        }

        ++pCommand->n20;
        if (bAnya && ACT5Q3_IsWaiting(pGame))
        {
            sub_00000001403D47E0(pGame, pUnit, 20);
            pCommand->n20 = 0;
            return;
        }
        sub_00000001403D4CA0(pGame, pUnit, pCommand->nTargetType, pCommand->y);
        return;
    }
    sub_000000014046B330(pGame, pUnit);
    sub_00000001403D47E0(pGame, pUnit, 40);
}
