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
struct D2DrlgRoomStrc
{
    char unk0x00[0x50];
    unsigned int dwFlags;                   // 0x50
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
struct D2GameStrc;
struct D2MissileDataStrc;
struct D2MissileExtraStrc
{
    bool bDone;                             // 0x00
};
struct D2MissileDataStrc
{
    char unk0x00[0x30];
    D2MissileExtraStrc tExtra;              // 0x30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0xC];
    D2MissileDataStrc* pMissileData;        // 0x010
    char unk0x018[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_000000014036AF70(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, int nMask, D2ActiveRoomStrc** ppFreeRoom);   // 0x000000014036AF70
struct Owner_1403682F0;
int sub_00000001403682F0(Owner_1403682F0* pOwner, int nId);   // 0x00000001403682F0
struct SpawnArgs_140430680
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    unsigned int n20;                       // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int n2C;                                // 0x2C
    unsigned short n30;                     // 0x30
    void* p38;                              // 0x38
};
void* Spawn(SpawnArgs_140430680* pArgs);   // 0x000000014042FF30

// The helpers defined inline have no call here: the link inlined them.
inline D2UnitStrc* D2GAME_SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nClassId, int nMode, int n2C, unsigned short nFlags)
{
    SpawnArgs_140430680 t;
    t.p38 = nullptr;
    t.n20 = 0;
    t.n18 = nClassId;
    t.n1C = nMode;
    t.pRoom = pRoom;
    t.pGame = pGame;
    t.n2C = n2C;
    t.p10 = nullptr;
    t.n30 = nFlags;
    t.nX = nX;
    t.nY = nY;
    return static_cast<D2UnitStrc*>(Spawn(&t));
}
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
inline D2MissileExtraStrc* MISSILES_GetExtra(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3 && pUnit->pMissileData)
        return &pUnit->pMissileData->tExtra;
    return nullptr;
}

// Marks the missile as done and, while the quest allows it, brings a monster of class 521 out where it is.
// 0x0000000140401950
void sub_0000000140401950(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (D2MissileExtraStrc* pExtra = MISSILES_GetExtra(pUnit))
        pExtra->bDone = true;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (sub_00000001403682F0((Owner_1403682F0*)pGame, 36))
    {
        D2ActiveRoomStrc* pFreeRoom = nullptr;
        D2CoordStrc tCoord;
        UNITS_GetCoords(pUnit, &tCoord);
        tCoord.nX -= 5;
        tCoord.nY -= 5;
        sub_000000014036AF70(pGame, pRoom, &tCoord, 5, 0x400, &pFreeRoom);
        if (pFreeRoom)
            D2GAME_SpawnMonster(pGame, pFreeRoom, tCoord.nX, tCoord.nY, 521, 1, 4, 0x42);
    }
    D2_ASSERT(pRoom);
    pRoom->data->dwFlags &= ~0x400000;
}
