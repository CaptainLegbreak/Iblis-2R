#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

struct D2PlayerDataStrc
{
    char _unk0x00[0xA0];
    unsigned int nValueA0;                // 0xA0
    unsigned int nPortalId;         // 0xA4
};

struct D2TimerArgStrc
{
    char _unk0x00[0x08];
    unsigned int dwUnitId;                  // 0x08
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    char _unk0x0C[0x10 - 0x0C];
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char _unk0x18[0xB2 - 0x18];
    unsigned short nSoundId;             // 0xB2
    char _unk0xB4[0xB8 - 0xB4];
    D2UnitStrc* pSoundSync;                // 0xB8
    char _unk0xC0[0xD0 - 0xC0];
    D2TimerArgStrc* pTimerArg;              // 0xD0
    char _unk0xD8[0x124 - 0xD8];
    unsigned int dwFlags;                   // 0x124
    char _unk0x128[0x158 - 0x128];
    D2UnitStrc* pListNext;                  // 0x158
};

void sub_000000014030FE10(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030FE10
D2UnitStrc* SUNIT_GetPortalOwner(D2GameStrc* pGame, D2UnitStrc* pPortal);   // 0x0000000140378B50
void sub_000000014038EF90(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014038EF90
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

// Its verified body: the link knew it leaves r8 alone.
// 0x0000000140377260
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppUnitList = sub_0000000140377260(nUnitType, pGame, nUnitGUID);
    if (!ppUnitList)
    {
        return nullptr;
    }

    for (D2UnitStrc* pUnit = ppUnitList[0]; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->dwUnitId == nUnitGUID)
        {
            return pUnit;
        }
    }
    return nullptr;
}

inline void OBJECTS_SetUnitIdInTimerArg(D2UnitStrc* pPortal, unsigned int nUnitId)
{
    D2_ASSERT(pPortal);
    D2TimerArgStrc* pTimerArg = pPortal->pTimerArg;
    if (pTimerArg)
    {
        pTimerArg->dwUnitId = nUnitId;
    }
}

inline unsigned int PLAYER_TakePendingPortalId(D2UnitStrc* pPlayer)
{
    D2_ASSERT(pPlayer);
    D2_ASSERT(pPlayer->dwUnitType == 0);
    const unsigned int nPortalId = pPlayer->pPlayerData->nPortalId;
    pPlayer->pPlayerData->nPortalId = 0xFFFFFFFF;
    return nPortalId;
}

inline void PLAYER_SetUniqueIdInPlayerData(D2UnitStrc* pPlayer, unsigned int nUnitGUID)
{
    D2_ASSERT(pPlayer->dwUnitType == 0);
    D2PlayerDataStrc* pPlayerData = pPlayer->pPlayerData;
    D2_ASSERT(pPlayerData);
    pPlayerData->nValueA0 = nUnitGUID;
}

inline void SUNIT_AttachSound(D2UnitStrc* pUnit, int nUpdateType, D2UnitStrc* pUpdateUnit)
{
    pUnit->nSoundId = static_cast<unsigned short>(nUpdateType);
    pUnit->pSoundSync = pUpdateUnit;
    sub_00000001402AA2B0(pUnit);
    pUnit->dwFlags |= 0x400;
}

// Hands a new town portal to the player who opened it: the old one goes, both ends learn their owner.
// After the end of Iblis-Codex's SKILLITEM_pSpell02_CastPortal.
// 0x000000014031CD70
void SKILLITEM_FinishPortal(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    const unsigned int nPortalId = PLAYER_TakePendingPortalId(pPlayer);
    D2UnitStrc* pPortal = SUNIT_GetServerUnit(pGame, 2, nPortalId);
    D2_ASSERT(pPortal);
    sub_000000014030FE10(pGame, pPlayer);
    PLAYER_SetUniqueIdInPlayerData(pPlayer, pPortal->dwUnitId);
    OBJECTS_SetUnitIdInTimerArg(pPortal, pPlayer->dwUnitId);
    OBJECTS_SetUnitIdInTimerArg(SUNIT_GetPortalOwner(pGame, pPortal), pPlayer->dwUnitId);
    sub_000000014038EF90(pGame, SUNIT_GetPortalOwner(pGame, pPortal));
    sub_000000014038EF90(pGame, pPortal);
    SUNIT_AttachSound(pPlayer, 7, nullptr);
}
