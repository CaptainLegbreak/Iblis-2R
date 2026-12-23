#include "D2Assert.h"

struct D2ActiveRoomStrc;

enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1,
    UNIT_OBJECT = 2,
    UNIT_MISSILE = 3,
    UNIT_ITEM = 4,
    UNIT_TILE = 5,
};

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char _unk0x08[0x50 - 0x08];
    int nSkillId;                           // 0x50
    char _unk0x54[0x60 - 0x54];
    unsigned int nFootprintMask;            // 0x60
    char _unk0x64[0xBD - 0x64];
    unsigned char nLevel;                   // 0xBD
};

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    D2CoordStrc tGameCoords;                // 0x10
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x38 - 0x04];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};

union EventArg_140134EA0
{
    int nValue;
    void* pValue;
};

struct UnitEvent_140134EA0
{
    EventArg_140134EA0 aArgs[7];
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned short sub_00000001402AB0A0(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x00000001402AB0A0
void sub_00000001400D1BF0(int nEvent, D2UnitStrc* pUnit, void* pArg, int nValue);   // 0x00000001400D1BF0

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline int PATH_GetXPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosX;
}

inline int PATH_GetYPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosY;
}

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetXPosition(pUnit->pDynamicPath);
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetYPosition(pUnit->pDynamicPath);
        return 0;
    }
}

inline unsigned int PATH_GetFootprintMask(D2DynamicPathStrc* pPath)
{
    if (!pPath)
    {
        return 0xFFFF;
    }
    return pPath->nFootprintMask;
}

// Sends a unit nScale steps away from pTarget with event nEvent; false when the next step is blocked.
// After Iblis-Codex's GFX_StepAwayFromUnit (1.14d 0x004B07A0).
// 0x0000000140134F70
int GFX_StepAwayFromUnit(D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nScale, int nEvent, int nArg)
{
    const int nUnitX = UNITS_GetXPosition(pUnit);
    const int nUnitY = UNITS_GetYPosition(pUnit);
    const int nTargetX = UNITS_GetXPosition(pTarget);
    const int nTargetY = UNITS_GetYPosition(pTarget);

    int nDirX = 0;
    int nDirY = 0;
    if ((unsigned int)nTargetX > (unsigned int)nUnitX)
    {
        nDirX = -1;
    }
    if ((unsigned int)nTargetX < (unsigned int)nUnitX)
    {
        nDirX = 1;
    }
    if ((unsigned int)nTargetY > (unsigned int)nUnitY)
    {
        nDirY = -1;
    }
    if ((unsigned int)nTargetY < (unsigned int)nUnitY)
    {
        nDirY = 1;
    }

    D2_ASSERT(pUnit->dwUnitType != UNIT_TILE);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    const unsigned int nMask = PATH_GetFootprintMask(pPath);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (sub_00000001402AB0A0(pRoom, nDirX + nUnitX, nDirY + nUnitY, nMask))
    {
        return 0;
    }

    UnitEvent_140134EA0 tEvent;
    tEvent.aArgs[0].nValue = nUnitX + nScale * nDirX;
    tEvent.aArgs[1].nValue = nUnitY + nScale * nDirY;
    tEvent.aArgs[2].pValue = nullptr;
    tEvent.aArgs[3].nValue = pPath->nSkillId;
    tEvent.aArgs[4].nValue = nArg;
    tEvent.aArgs[5].nValue = pPath->nLevel;
    sub_00000001400D1BF0(nEvent, pUnit, &tEvent, 0);
    return 1;
}
