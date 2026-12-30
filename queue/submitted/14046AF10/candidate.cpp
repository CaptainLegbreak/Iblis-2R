#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActQuestStrc;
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
    int dwMode;                             // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x80];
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

inline D2UnitStrc* AIUTIL_GetNearestPlayer(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pCombat)
{
    if (!UNITS_GetRoom(pUnit))
        return nullptr;
    D2AiTargetArgsStrc tArgs;
    tArgs.pTarget = nullptr;
    tArgs.nDistance = 0x7FFFFFFF;
    sub_00000001403BC5D0(pGame, pUnit, &tArgs, sub_00000001403D4440, 2);
    if (!tArgs.pTarget)
        return pUnit;
    if (tArgs.nDistance < 4)
        *pCombat = 1;
    return tArgs.pTarget;
}

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2Quest11Strc
{
    char unk0x00[0x1C];
    unsigned char b1C;                      // 0x1C
    unsigned char b1D;                      // 0x1D
    char unk0x1E[0x16];
    D2CoordStrc tCoords;                    // 0x34
    char unk0x3C[8];
    unsigned short n44;                     // 0x44
};
struct D2ActQuestStrc
{
    int nQuest;                             // 0x00
    char unk0x04[0x1C];
    D2Quest11Strc tQuestDataEx;             // 0x20
    char unk0x68[0x2A8];
    D2ActQuestStrc* pNext;                  // 0x310
};
bool sub_0000000140469350(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140469350
bool sub_0000000140469420(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam);   // 0x0000000140469420
int sub_00000001403BACE0(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001403BACE0
unsigned int sub_00000001403BB020(D2UnitStrc* pUnit, int nX, int nY);   // 0x00000001403BB020
void sub_00000001403D4CA0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY);   // 0x00000001403D4CA0
void sub_00000001403D5630(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nFlag, unsigned short nArg5);   // 0x00000001403D5630
// iblis: differs the same objects under the type names this unit uses
int AITACTICS_WalkCloseToUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nDistance);   // 0x00000001403D5110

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
inline int ACT2Q4_IsAtHome(D2GameStrc* pGame)
{
    D2ActQuestStrc* pQuestData = QUESTS_GetQuestData(pGame, 11);
    if (!pQuestData)
        return 1;
    D2Quest11Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (pQuestDataEx->b1C || pQuestDataEx->b1D)
        return 0;
    if (pQuestDataEx->n44 == 2)
        return 1;
    return 0;
}
inline int ACT2Q4_GetPortalCoords(D2GameStrc* pGame, D2CoordStrc* pCoords)
{
    D2ActQuestStrc* pQuestData = QUESTS_GetQuestData(pGame, 11);
    if (pQuestData)
    {
        D2Quest11Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
        if (pQuestDataEx->b1C)
        {
            *pCoords = pQuestDataEx->tCoords;
            return 1;
        }
        if (pQuestDataEx->b1D)
        {
            *pCoords = pQuestDataEx->tCoords;
            pCoords->nY -= 4;
            return 1;
        }
    }
    return 0;
}
inline int ACT2Q4_IsFinished(D2GameStrc* pGame)
{
    D2ActQuestStrc* pQuestData = QUESTS_GetQuestData(pGame, 11);
    if (pQuestData)
    {
        D2Quest11Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
        if (pQuestDataEx->n44 == 2)
            return 1;
    }
    return 0;
}

// Walks between its place and where its quest sends it, and otherwise keeps near its place, now and then walking to a near player.
// 0x000000014046AF10
void sub_000000014046AF10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    if (sub_0000000140469350(pGame, pUnit))
        return;
    AiCommand* pCommand = AIGENERAL_GetAiCommandFromParam(pUnit, 7);
    if (!ACT2Q4_IsAtHome(pGame))
    {
        D2CoordStrc tCoords;
        tCoords.nX = pCommand->nTargetType;
        tCoords.nY = pCommand->y;
        int bHome = 1;
        if (ACT2Q4_GetPortalCoords(pGame, &tCoords))
            bHome = 0;
        if (pCommand->nKind < pGame->frame && pGame->frame - pCommand->nKind < 200)
        {
            sub_00000001403D47E0(pGame, pUnit, 20);
            return;
        }
        if (sub_00000001403BB020(pUnit, tCoords.nX, tCoords.nY) > 1)
        {
            sub_00000001403D4CA0(pGame, pUnit, tCoords.nX, tCoords.nY);
            pCommand->nKind = pGame->frame;
            return;
        }
        if (bHome)
        {
            if (!sub_0000000140469420(pGame, pUnit, pAiTickParam))
                sub_00000001403D47E0(pGame, pUnit, 20);
            else
                pCommand->nKind = pGame->frame;
        }
        else
            sub_00000001403D47E0(pGame, pUnit, 20);
        return;
    }
    if (pCommand)
    {
        int nDistance = 0;
        int bNear;
        D2UnitStrc* pPlayer = AIUTIL_GetNearestPlayer(pGame, pUnit, &bNear);
        nDistance = sub_00000001403BACE0(pUnit, pPlayer);
        if (ACT2Q4_IsFinished(pGame) && sub_00000001403BB020(pUnit, pCommand->nTargetType, pCommand->y - 3) > 2)
        {
            sub_00000001403D4CA0(pGame, pUnit, pCommand->nTargetType, pCommand->y - 3);
            return;
        }
        if (sub_00000001403BB020(pUnit, pCommand->nTargetType, pCommand->y - 3) > 7)
        {
            sub_00000001403D4CA0(pGame, pUnit, pCommand->nTargetType, pCommand->y - 3);
            return;
        }
        if (!sub_0000000140469420(pGame, pUnit, pAiTickParam) && pPlayer && pPlayer != pUnit)
        {
            if (pPlayer->dwUnitType == 0)
            {
                if (nDistance < 12)
                {
                    if (SEED_RollLimited(UNITS_GetSeed(pUnit), 1000) < 100)
                        sub_00000001403D5630(pGame, pUnit, pPlayer, 2, 0);
                    sub_00000001403D47E0(pGame, pUnit, 200);
                    return;
                }
                sub_00000001403D47E0(pGame, pUnit, 20);
            }
            if (SEED_RollLimited(UNITS_GetSeed(pUnit), 1000) < 50)
            {
                AITACTICS_WalkCloseToUnit(pGame, pUnit, 3);
                sub_00000001403D47E0(pGame, pUnit, 120);
                return;
            }
        }
    }
    sub_00000001403D47E0(pGame, pUnit, 120);
}
