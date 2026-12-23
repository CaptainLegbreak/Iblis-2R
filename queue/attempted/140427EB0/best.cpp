#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
};
struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    D2CoordStrc tCoord;                     // 0x10
};
struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
struct D2GameStrc
{
    char unk0x00000[0x104];
    unsigned char nDifficulty;              // 0x104
    char unk0x00105[0x18F7C - 0x105];
    int bPortalOpen;                        // 0x18F7C
};
struct D2ObjectDataStrc
{
    void* pRecord;                          // 0x00
    unsigned char nInteractType;            // 0x08
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0xC];
    D2ObjectDataStrc* pObjectData;          // 0x010
    char unk0x018[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
    char unk0x040[0xB2 - 0x40];
    unsigned short wEvent;                  // 0x0B2
    char unk0x0B4[4];
    D2UnitStrc* pEventUnit;                 // 0x0B8
    char unk0x0C0[0x124 - 0xC0];
    unsigned int dwFlags;                   // 0x124
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_000000014036AF70(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, int nMask, D2ActiveRoomStrc** ppFreeRoom, int nAct, int nLine);   // 0x000000014036AF70
// iblis: differs all eight parameters; the last two (the act and a source line) are never stored and only keep their room in the frame
int sub_00000001403B4430(D2GameStrc* pGame, D2UnitStrc* pSource, D2ActiveRoomStrc* pRoom, int nX, int nY, int nLevelId, D2UnitStrc** ppObject, int nObjectId, int nArg9, int nArg10);   // 0x00000001403B4430
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

inline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        *pCoord = pUnit->pStaticPath->tCoord;
        break;
    default:
        if (pUnit->pDynamicPath)
        {
            pCoord->nX = pUnit->pDynamicPath->wPosX;
            pCoord->nY = pUnit->pDynamicPath->wPosY;
        }
        else
        {
            pCoord->nX = 0;
            pCoord->nY = 0;
        }
        break;
    }
}
inline void UNITS_SetInteractType(D2UnitStrc* pUnit, unsigned char nType)
{
    if (!pUnit)
        return;
    D2_ASSERT(pUnit->dwUnitType == 2);
    pUnit->pObjectData->nInteractType = nType;
}
inline void UNITS_SetEvent(D2UnitStrc* pUnit, unsigned short wEvent)
{
    D2_ASSERT(pUnit);
    pUnit->pEventUnit = pUnit;
    pUnit->wEvent = wEvent;
    sub_00000001402AA2B0(pUnit);
    pUnit->dwFlags |= 0x400;
}

union Found_140427EB0
{
    D2ActiveRoomStrc* pRoom;
    D2UnitStrc* pPortal;
};

// Opens the portal to level 136 beside the unit, in the last level's hell version and once a game; says so on the
// unit when there is no room for it. Returns whether the portal was opened.
// 0x0000000140427EB0
int sub_0000000140427EB0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom || pRoom->data->pLevel->nLevelId != 109 || pGame->nDifficulty != 2 || pGame->bPortalOpen)
        return 0;
    Found_140427EB0 tFound;
    tFound.pRoom = nullptr;
    D2CoordStrc tCoord;
    UNITS_GetCoords(pUnit, &tCoord);
    // non-original: the game goes first here; link-time code generation dropped that argument, so nothing is set up for it
    sub_000000014036AF70(nullptr, pRoom, &tCoord, 3, 0x400, &tFound.pRoom, 5, 1);
    if (tFound.pRoom)
    {
        if (sub_00000001403B4430(pGame, pUnit, tFound.pRoom, tCoord.nX, tCoord.nY, 136, &tFound.pPortal, 60, 0, 0))
        {
            UNITS_SetInteractType(tFound.pPortal, 136);
            pGame->bPortalOpen = 1;
            return 1;
        }
    }
    UNITS_SetEvent(pUnit, 21);
    return 0;
}
