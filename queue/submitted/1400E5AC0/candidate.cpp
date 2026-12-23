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

struct D2ObjectsTxt
{
    char _unk0x00[0x98];
    unsigned int dwFrameCnt[8];             // 0x98
    char _unk0xB8[0xD8 - 0xB8];
    unsigned char nBlocksLight[8];          // 0xD8
    char _unk0xE0[0xE9 - 0xE0];
    unsigned char nStart[8];                // 0xE9
};

struct D2ObjectDataStrc
{
    D2ObjectsTxt* pObjectTxt;               // 0x00
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x0C - 0x04];
    int mode;                         // 0x0C
    D2ObjectDataStrc* pObjectData;          // 0x10
    char _unk0x18[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char _unk0x40[0x5C - 0x40];
    int nCurrentFramePrecise;               // 0x5C
    char _unk0x60[0x124 - 0x60];
    unsigned int dwFlags;                   // 0x124
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int sub_0000000140075CF0(D2UnitStrc* pUnit, int nMode);   // 0x0000000140075CF0
void sub_00000001400E2A20(D2UnitStrc* pUnit);   // 0x00000001400E2A20
// iblis: differs its second parameter is never read and link-time code generation dropped it at every call
void sub_000000014027E980(D2UnitStrc* pUnit);   // 0x000000014027E980
void sub_000000014027EAC0(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014027EAC0

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline int PATH_GetXPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosX;
}

__forceinline int PATH_GetYPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosY;
}

__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetXPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetYPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

// Opens or closes a door or another object with modes, plays the change where there is one, and blocks or frees its
// place. After Iblis-Codex's OBJECT_SetDoorMode.
// 0x00000001400E5AC0
void OBJECT_SetDoorMode(D2UnitStrc* pUnit, int bSelectable, int nMode)
{
    D2ObjectsTxt* pTxt = pUnit->pObjectData->pObjectTxt;
    D2_ASSERT(nMode < 8);
    if (nMode == 0 && pUnit->mode == 2 && pTxt->dwFrameCnt[3] != 0x100)
    {
        pUnit->nCurrentFramePrecise = pTxt->nStart[0];
        sub_0000000140075CF0(pUnit, 3);
        sub_00000001400E2A20(pUnit);
        pUnit->dwFlags &= ~2;
        const int nY = UNITS_GetYPosition(pUnit);
        const int nX = UNITS_GetXPosition(pUnit);
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        sub_000000014027EAC0(pUnit, pRoom, nX, nY);
    }
    else if (nMode == 2 && pUnit->mode == 0 && pTxt->dwFrameCnt[1] != 0x100)
    {
        sub_0000000140075CF0(pUnit, 1);
        sub_00000001400E2A20(pUnit);
        pUnit->dwFlags &= ~2;
        pUnit->nCurrentFramePrecise = pUnit->pObjectData->pObjectTxt->nStart[2];
    }
    else
    {
        if (bSelectable)
        {
            pUnit->dwFlags |= 2;
        }
        else
        {
            pUnit->dwFlags &= ~2;
        }

        const int nCurrentMode = pUnit->mode;
        if (nMode != nCurrentMode)
        {
            if (nMode == 4 || nMode == 2 || nMode == 5)
            {
                if (nCurrentMode != 5 && nCurrentMode != 2 && nCurrentMode != 4)
                {
                    sub_000000014027E980(pUnit);
                }
            }
            else if (nMode == 0 && nCurrentMode != 0)
            {
                const int nY = UNITS_GetYPosition(pUnit);
        const int nX = UNITS_GetXPosition(pUnit);
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        sub_000000014027EAC0(pUnit, pRoom, nX, nY);
            }

            sub_0000000140075CF0(pUnit, nMode);
            sub_00000001400E2A20(pUnit);
        }
        pUnit->nCurrentFramePrecise = pUnit->pObjectData->pObjectTxt->nStart[nMode];
    }

    unsigned int* pFlags = &pUnit->dwFlags;
    if (!pTxt->nBlocksLight[(unsigned int)pUnit->mode])
    {
        *pFlags |= 0x20;
    }
    else
    {
        *pFlags &= ~0x20;
    }
}
