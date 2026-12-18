// 0x000000014058E090  Source/D2Game/Objects/ObjMode.cpp
// iblis: std:c++17
// Object operate function 8 (Iblis-Codex OBJECTS_OperateFunction08_Door): opens a closed door (a locked one needs
// the key), closes an open one when nothing stands in it, at most once every 500 ms. Rewritten for D2R from the
// disassembly: the clock is 64 bits and the collision path is restored after the mode change.
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2SeedStrc;
struct D2GameStrc;

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
    D2SeedStrc* pSeed;                               // +0x18
    int nObjectIdx;                                  // +0x20
};

unsigned long long sub_000000014120D720();   // 0x000000014120D720
// iblis: differs this unit's calls need this shape (bytes equal with it; found by the C++ standard sweep)
unsigned long long UNITS_GetTimestamp(const D2UnitStrc* pUnit);   // 0x000000014034B990
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
int sub_00000001404712A0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001404712A0
void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pTarget);   // 0x0000000140491960
void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord);   // 0x000000014034A040
int sub_000000014034B620_GetCachedValue(D2UnitStrc* pUnit);   // 0x000000014034B620
int sub_000000014034B580(D2UnitStrc* pUnit);   // 0x000000014034B580
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
unsigned short COLLISION_CheckMaskWithSizeXY(D2ActiveRoomStrc* pRoom, int nX, int nY, int nSizeX, int nSizeY, int nMask);   // 0x0000000140364B20
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
void UNITS_BlockCollisionPath(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x00000001403489A0
void sub_000000014034F340_SetTimestamp(D2UnitStrc* pUnit, unsigned long long nTimestamp);   // 0x000000014034F340

// 0x000000014058E090
int OBJECTS_OperateFunction08_Door(D2ObjOperateFnStrc* pOp)
{
    const long long nNow = sub_000000014120D720();
    if (nNow < static_cast<long long>(UNITS_GetTimestamp(pOp->hObject) + 500))
    {
        return 0;
    }

    switch (UNITS_GetUnitMode(pOp->hObject))
    {
    case 6:
        if (!sub_00000001404712A0(pOp->pGame, pOp->hPlayer))
        {
            SUNIT_AttachSound(pOp->hPlayer, 23, pOp->hPlayer);
            return 1;
        }
    case 0:
        UNITS_ChangeAnimMode(pOp->hObject, 2);
        break;
    case 2:
    {
        D2CoordStrc tCoords;
        UNITS_GetCoords(pOp->hObject, &tCoords);
        const int nSizeY = sub_000000014034B620_GetCachedValue(pOp->hObject);
        const int nSizeX = sub_000000014034B580(pOp->hObject);
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pOp->hObject);
        if (!COLLISION_CheckMaskWithSizeXY(pRoom, tCoords.nX, tCoords.nY, nSizeX, nSizeY, 0x8180))
        {
            UNITS_ChangeAnimMode(pOp->hObject, 0);
        }
        else
        {
            const int nSizeY2 = sub_000000014034B620_GetCachedValue(pOp->hObject);
            const int nSizeX2 = sub_000000014034B580(pOp->hObject);
            D2ActiveRoomStrc* pRoom2 = UNITS_GetRoom(pOp->hObject);
            if (COLLISION_CheckMaskWithSizeXY(pRoom2, tCoords.nX, tCoords.nY, nSizeX2, nSizeY2, 0x8000))
            {
                UNITS_ChangeAnimMode(pOp->hObject, 4);
            }
        }

        if (UNITS_GetUnitMode(pOp->hObject) == 0)
        {
            UNITS_BlockCollisionPath(pOp->hObject, UNITS_GetRoom(pOp->hObject), tCoords.nX, tCoords.nY);
        }

        break;
    }
    default:
        return 0;
    }

    sub_000000014034F340_SetTimestamp(pOp->hObject, nNow);
    return 1;
}
