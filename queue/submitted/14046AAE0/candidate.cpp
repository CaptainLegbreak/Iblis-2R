#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActQuestStrc;
struct D2QuestControlStrc
{
    D2ActQuestStrc* pFirst;                 // 0x00
};
struct D2GameStrc
{
    char unk0x0000[0x21D8];
    D2QuestControlStrc* pQuestControl;      // 0x21D8
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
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
    D2PlayerDataStrc* pPlayerData;          // 0x010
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
    char unk0x00[0x48];
    int nCountdown;                         // 0x48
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

struct ModeChange
{
    int nMode;                              // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* target;                     // 0x10
    int x;                                  // 0x18
    int y;                                  // 0x1C
    void* pReserved20;                      // 0x20
    void* pReserved28;                      // 0x28
};
void sub_000000014038CB80(D2UnitStrc* pUnit, int nMode, ModeChange* pModeChange);   // 0x000000014038CB80
void D2GAME_ModeChange(D2GameStrc* pGame, ModeChange* pModeChange, int bSet);   // 0x000000014038C4A0

 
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

struct D2ActQuestStrc
{
    int nQuest;                             // 0x00
    char unk0x04[0x1C];
    char tQuestDataEx[0x2F0];               // 0x20
    D2ActQuestStrc* pNext;                  // 0x310
};
struct D2Quest13Strc
{
    char unk0x00[0xF];
    unsigned char b0F;                      // 0x0F
    unsigned char unk0x10;
    unsigned char b11;                      // 0x11
    char unk0x12[0x2B];
    unsigned char b3D;                      // 0x3D
    char unk0x3E[2];
    D2UnitStrc* pUnit;                      // 0x40
    unsigned char bFound;                   // 0x48
};
struct D2Quest22Strc
{
    char unk0x00[0x12];
    unsigned char b12;                      // 0x12
    unsigned char b13;                      // 0x13
    char unk0x14[4];
    D2UnitStrc* pUnit;                      // 0x18
    unsigned char bFound;                   // 0x20
};
bool sub_0000000140354320(D2UnitStrc* u);   // 0x0000000140354320
int sub_00000001403BACE0(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001403BACE0
int sub_000000014046A9A0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014046A9A0
void sub_00000001403BA4B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001403BA4B0
// iblis: differs the same object under the type this unit uses
void sub_00000001403E6910(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001403E6910
// iblis: differs the same object under the type this unit uses
int sub_00000001403B7EB0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001403B7EB0
int sub_00000001403E5F30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001403E5F30
void sub_000000014032D800(D2GameStrc* pGame, void (*pfnCallback)(D2GameStrc*, D2UnitStrc*, void*), void* pArg);   // 0x000000014032D800
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, int (*pfnCallback)(D2GameStrc*, D2UnitStrc*, void*));   // 0x000000014032D5F0

__forceinline void AITACTICS_ChangeModeAndTargetCoordinates(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, int nX, int nY)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nMode, &tModeChange);
    tModeChange.x = nX;
    tModeChange.y = nY;
    D2GAME_ModeChange(pGame, &tModeChange, 1);
}
inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0xFFFFFFFFu;
    return pUnit->dwClassId;
}

inline void SUNIT_SetSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pTarget)
{
    D2_ASSERT(pUnit);
    pUnit->pSoundSync = pTarget;
    pUnit->nSoundId = nSoundId;
    sub_0000000140262540(pUnit);
    pUnit->dwFlagEx |= 0x400;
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
inline int ACT2Q6_IsTyraelDone(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2ActQuestStrc* pQuestData = QUESTS_GetQuestData(pGame, 13);
    if (!pQuestData)
        return 0;
    D2Quest13Strc* pQuestDataEx = (D2Quest13Strc*)&pQuestData->tQuestDataEx;
    if (pQuestDataEx->b3D)
        return 1;
    if (pQuestDataEx->b0F && !pQuestDataEx->b11)
    {
        pQuestDataEx->bFound = 0;
        pQuestDataEx->pUnit = pUnit;
        sub_000000014032D800(pGame, sub_00000001403BA4B0, pQuestDataEx);
        if (!pQuestDataEx->bFound)
        {
            SUNIT_IterateUnitsOfType(pGame, 0, nullptr, reinterpret_cast<int (*)(D2GameStrc*, D2UnitStrc*, void*)>(sub_00000001403B7EB0));
            pQuestDataEx->b11 = 1;
        }
    }
    return 0;
}
inline int ACT4Q1_IsIzualGhostDone(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2ActQuestStrc* pQuestData = QUESTS_GetQuestData(pGame, 22);
    if (!pQuestData)
        return 0;
    D2Quest22Strc* pQuestDataEx = (D2Quest22Strc*)&pQuestData->tQuestDataEx;
    if (!pQuestDataEx->b12)
        return 0;
    pQuestDataEx->bFound = 0;
    pQuestDataEx->pUnit = pUnit;
    sub_000000014032D800(pGame, sub_00000001403E6910, pQuestDataEx);
    if (pQuestDataEx->bFound)
        return 0;
    if (!pQuestDataEx->b13)
    {
        SUNIT_IterateUnitsOfType(pGame, 0, nullptr, reinterpret_cast<int (*)(D2GameStrc*, D2UnitStrc*, void*)>(sub_00000001403E5F30));
        pQuestDataEx->b13 = 1;
    }
    return 1;
}

// Tyrael in the tomb and Izual's ghost: greets the nearest player now and then; with no player near it leaves once its quest is done.
// 0x000000014046AAE0
void sub_000000014046AAE0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    int bNear = 0;
    D2UnitStrc* pPlayer = AIUTIL_GetNearestPlayer(pGame, pUnit, &bNear);
    if (!pPlayer || pPlayer == pUnit)
    {
        const short nClassId = UNITS_GetClassId(pUnit);
        if (nClassId == 251)
        {
            if (ACT2Q6_IsTyraelDone(pGame, pUnit) && sub_000000014046A9A0(pGame, pUnit))
            {
                AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 0, 0, 0);
                return;
            }
        }
        else if (nClassId == 406 && ACT4Q1_IsIzualGhostDone(pGame, pUnit) && sub_000000014046A9A0(pGame, pUnit))
        {
            AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 0, 0, 0);
            return;
        }
        sub_00000001403D47E0(pGame, pUnit, 20);
        return;
    }
    const int nDistance = sub_00000001403BACE0(pUnit, pPlayer);
    if (sub_0000000140354320(pPlayer))
    {
        sub_00000001403D47E0(pGame, pUnit, 10);
        return;
    }
    if (PLAYER_CountBoundTo(pUnit))
    {
        sub_00000001403D47E0(pGame, pUnit, 10);
        return;
    }
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    if (nDistance < 24)
    {
        if (!pAiControl->nCountdown)
        {
            pAiControl->nCountdown = 60;
            if (pPlayer->dwUnitType == 0)
                SUNIT_SetSound(pUnit, 19, pPlayer);
        }
        else
            --pAiControl->nCountdown;
    }
    else
    {
        if (pAiControl->nCountdown <= 0)
            pAiControl->nCountdown = 60;
        --pAiControl->nCountdown;
    }
    sub_00000001403D47E0(pGame, pUnit, 20);
}
