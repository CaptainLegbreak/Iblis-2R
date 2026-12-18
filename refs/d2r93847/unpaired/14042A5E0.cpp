// 0x000000014042A5E0  Source/D2Game/Player/PlrModes.cpp
// Adapted from Iblis-Codex's PLRMODE_StartXY_Dead (1.14d, Source/D2Game/Player/PlrModes.cpp).

#include "D2Assert.h"

struct D2GameStrc;
struct D2ClientStrc;
struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int PATH_GetXPosition(D2DynamicPathStrc* hPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* hPath);   // 0x0000000140341A30
D2UnitStrc* PLRMODE_CreateDeadBody(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, D2ActiveRoomStrc* pRoom);   // 0x000000014042C110
void UNITS_SetFlag(D2UnitStrc* pUnit, unsigned int dwFlag, int bSet);   // 0x000000014034E140
void sub_00000001404FF000_UpdatePets(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001404FF000
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void CLIENTS_SetFlag(D2ClientStrc* pClient, int nFlag, int bSet);   // 0x00000001404862B0
int CLIENTS_CheckFlag(D2ClientStrc* pClient, int nFlag);   // 0x0000000140486900
void sub_0000000140406E10(D2GameStrc* pGame);   // 0x0000000140406E10
void SUNIT_SetCombatMode(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode);   // 0x0000000140491130
void SUNIT_InitializeAnimation(D2UnitStrc* ptUnit);   // 0x00000001404919C0
void PLRMODE_FinalizeDeath(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014042E7C0
void D2GAME_DeletePlayerPerFrameEvents(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048F820

static __forceinline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    }

    return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
}

static __forceinline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    }

    return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
}

// 0x000000014042A5E0
void PLRMODE_StartXY_Dead(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    PLRMODE_CreateDeadBody(pGame, pUnit, CLIENTS_GetUnitX(pUnit), CLIENTS_GetUnitY(pUnit), pRoom);
    UNITS_SetFlag(pUnit, 0x1000000, 0);
    sub_00000001404FF000_UpdatePets(pGame, pUnit);

    D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pUnit);
    CLIENTS_SetFlag(pClient, 8, 1);
    if (CLIENTS_CheckFlag(pClient, 4))
    {
        sub_0000000140406E10(pGame);
    }

    SUNIT_SetCombatMode(pGame, pUnit, 0x11);
    SUNIT_InitializeAnimation(pUnit);
    PLRMODE_FinalizeDeath(pGame, pUnit);
    D2GAME_DeletePlayerPerFrameEvents(pGame, pUnit);
}
