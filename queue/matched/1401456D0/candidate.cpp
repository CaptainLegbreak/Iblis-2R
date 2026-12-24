// Whether a unit is drawn this frame: not when it is hidden or too far away, nor when a wall stands between it and the player.
// The helpers defined inline have no call here: the link inlined them.
#include "D2Assert.h"

struct D2StatListExStrc
{
    char pad000[0x1C];
    int dwFlags;                            // 0x01C
    char pad020[0xB30 - 0x20];
    unsigned int aStateBits[8];             // 0xB30
};
struct D2DrlgLevelStrc
{
    char pad000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char pad00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char pad00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    char pad010[0x88 - 0x10];
    D2StatListExStrc* stats;                // 0x088
    char pad090[0x128 - 0x90];
    unsigned int secondaryFlags;                 // 0x128
    char pad12C[0x1BD - 0x12C];
    unsigned char nVersion;                 // 0x1BD
};
struct D2DataTablesStrc
{
    char pad0000[0x2D0];
    int nStatesTxtRecordCount;              // 0x02D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
struct D2LevelsTxt
{
    char pad00[0x98];
    int bLineOfSight;                       // 0x98
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern int g_0000000141A88E00;   // 0x0000000141A88E00
extern int g_0000000141A88E04;   // 0x0000000141A88E04
extern int g_0000000141EEE5D0;   // 0x0000000141EEE5D0
extern int g_0000000141EDE58C;   // 0x0000000141EDE58C
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
int sub_000000014027E370(D2UnitStrc* pUnit);   // 0x000000014027E370
// iblis: differs the same object, seen through the types this unit names
int sub_000000014027E3F0(D2UnitStrc* pUnit);   // 0x000000014027E3F0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2LevelsTxt* sub_00000001402A06A0(unsigned char nVersion, int nLevelId);   // 0x00000001402A06A0
// iblis: differs the same object, seen through the types this unit names
int sub_00000001402830D0(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001402830D0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}
__forceinline bool STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    return DATATBLS_GetDataTables(pUnit->nVersion)->nStatesTxtRecordCount > nState && pUnit->stats && pUnit->stats->dwFlags < 0
        && (pUnit->stats->aStateBits[nState >> 5] & (1 << (nState & 31)));
}
inline int UNITS_CheckFlagEx(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (!pUnit)
        return 0;
    return (pUnit->secondaryFlags & nFlag) != 0;
}
inline int D2GFX_GetPerspective()
{
    if (g_0000000141A88E04)
        return g_0000000141A88E00;
    return 0;
}
inline int Absolute(int nValue)
{
    return nValue < 0 ? -nValue : nValue;
}
inline int DRLG_GetRoomLevelId(D2ActiveRoomStrc* pRoom)
{
    return pRoom->data->pLevel->nLevelId;
}

// 0x00000001401456D0
int sub_00000001401456D0(D2UnitStrc* pUnit, int bForce)
{
    if (!bForce && UNITS_CheckFlagEx(pUnit, 0x40000))
        return 0;
    // "<= 0" and not "== 0": the original tests the type again inside STATES_CheckState, which an equality would have made needless.
    if (pUnit && (unsigned int)pUnit->dwUnitType <= 0 && pUnit->mode == 0x11 && !STATES_CheckState(pUnit, 7))
        return 0;
    if (!bForce)
    {
        switch (UNITS_GetUnitType(pUnit))
        {
        case 1:
        case 2:
            if (STATES_CheckState(pUnit, 0x8F) || STATES_CheckState(pUnit, 0x92))
                return 0;
        }
    }

    const int nPerspective = D2GFX_GetPerspective();
    const int nX = sub_000000014027E370(pUnit);
    const int nY = sub_000000014027E3F0(pUnit);
    if (nPerspective)
    {
        if (Absolute(nX - g_0000000141EEE5D0) > 0x320000 || Absolute(nY - g_0000000141EDE58C) > 0x320000)
            return 0;
    }

    D2UnitStrc* pPlayer;
    switch (UNITS_GetUnitType(pUnit))
    {
    case 1:
        if (pUnit->mode == 0 || pUnit->mode == 0xC)
            goto visible;
    case 3:
    case 4:
        pPlayer = sub_0000000140073B10(g_PlayerIndex);
        break;
    case 0:
        pPlayer = sub_0000000140073B10(g_PlayerIndex);
        if (pPlayer == pUnit || pUnit->mode == 0 || pUnit->mode == 0x11)
            goto visible;
        break;
    default:
        goto visible;
    }

    if (pPlayer)
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
        if (!pRoom || sub_00000001402A06A0(pPlayer->nVersion, DRLG_GetRoomLevelId(pRoom))->bLineOfSight)
        {
            if (sub_00000001402830D0(pPlayer, pUnit))
            {
                pUnit->secondaryFlags &= ~0x80;
                return 0;
            }
        }
    }

visible:
    if (pUnit)
        pUnit->secondaryFlags |= 0x80;
    return 1;
}
