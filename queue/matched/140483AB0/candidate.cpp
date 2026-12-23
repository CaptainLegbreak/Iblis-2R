#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc;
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
    char unk0x168[0x140];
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

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
struct Unit;
void* sub_000000014027D6D0(Unit* pUnit);   // 0x000000014027D6D0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
void sub_0000000140414A50(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pContext, void* pfnCallback, int nFlag);   // 0x0000000140414A50
struct Best_14042C210;
D2UnitStrc* sub_000000014042C210(D2GameStrc* pGame, D2UnitStrc* pTarget, D2UnitStrc* pPlayer, Best_14042C210* pBest);   // 0x000000014042C210
D2UnitStrc* sub_0000000140415470(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pDistance, int* pCombat);   // 0x0000000140415470
void sub_000000014042C5B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDelay);   // 0x000000014042C5B0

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
void sub_00000001403E5120(D2UnitStrc* pUnit, int nMode, ModeChange* pModeChange);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pModeChange, int bSet);   // 0x00000001403E4A40

__forceinline void AITACTICS_ChangeModeAndTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTarget)
{
    ModeChange tModeChange;
    sub_00000001403E5120(pUnit, nMode, &tModeChange);
    tModeChange.target = pTarget;
    sub_00000001403E4A40(pGame, &tModeChange, 1);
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
                    int nId = -1;
                    if (pUnit)
                        nId = pUnit->dwUnitId;
                    if (pData->nOwnerId == nId)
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
    sub_0000000140414A50(pGame, pUnit, &tArgs, sub_000000014042C210, 2);
    if (!tArgs.pTarget)
        return pUnit;
    if (tArgs.nDistance < 4)
        *pCombat = 1;
    return tArgs.pTarget;
}

inline bool PLAYER_IsBusy(D2UnitStrc* pPlayer)
{
    D2ClientDataStrc* pData = static_cast<D2ClientDataStrc*>(sub_000000014027D6D0(reinterpret_cast<Unit*>(pPlayer)));
    return pData && pData->dwSignature == 0x1020304 && pData->pField0x40;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

// Two times in three. The two equal arms are inferred: the image keeps the remainder itself (sub, where `% 3 != 0` gives cmp),
// which it otherwise does only where a second comparison of the value follows, as in a switch with an arm per value.
inline bool AITACTICS_RollGreeting(D2UnitStrc* pUnit)
{
    switch (SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) % 3)
    {
    case 0:
        return false;
    case 1:
        return true;
    case 2:
        return true;
    default:
        return true;
    }
}

inline void SUNIT_SetSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pTarget)
{
    pUnit->pSoundSync = pTarget;
    pUnit->nSoundId = nSoundId;
    sub_00000001402AA2B0(pUnit);
}

// Waits while players near are bound to the unit; otherwise greets the nearest player now and then, or attacks a target near.
// 0x0000000140483AB0
void sub_0000000140483AB0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    if (PLAYER_CountBoundTo(pUnit))
    {
        sub_000000014042C5B0(pGame, pUnit, 10);
        return;
    }
    int bNear;                              // stays unset unless the player is closer than 4: the image reads its slot either way
    D2UnitStrc* pPlayer = AIUTIL_GetNearestPlayer(pGame, pUnit, &bNear);
    if (pPlayer && pPlayer->dwUnitType == 0 && !pPlayer->nField0xB0 && !PLAYER_IsBusy(pPlayer) && AITACTICS_RollGreeting(pUnit) && bNear)
    {
        D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
        if (pAiControl->nCountdown == 0)
        {
            pAiControl->nCountdown = 60;
            if (pPlayer->dwUnitType == 0)
            {
                SUNIT_SetSound(pUnit, 19, pPlayer);
                pUnit->dwFlagEx |= 0x400;
            }
        }
        else if (pAiControl->nCountdown < 0)
            pAiControl->nCountdown = 0;
        else if (pAiControl->nCountdown > 0)
            --pAiControl->nCountdown;
        sub_000000014042C5B0(pGame, pUnit, 20);
        return;
    }
    int nDistance;
    int bCombat;
    D2UnitStrc* pTarget = sub_0000000140415470(pGame, pUnit, &nDistance, &bCombat);
    if (pTarget && nDistance < 25)
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    sub_000000014042C5B0(pGame, pUnit, 50);
}
