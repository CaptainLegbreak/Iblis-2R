struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char unk0x00000[0x170];
    int dwGameFrame;                        // 0x00170
    char unk0x00174[0x1768C - 0x174];
    int aUnitIds[3];                        // 0x1768C
    int aModes[3];                          // 0x17698
};

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};

struct D2StaticPathStrc
{
    char unk0x00[0x10];
    D2CoordStrc tCoord;                     // 0x10
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    char unk0x010[0x38 - 0x10];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* p, int x, int y);   // 0x0000000140255D60
D2UnitStrc* sub_00000001403154C0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nClassId, int nX, int nY, int nMode, short nArg7);   // 0x00000001403154C0
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x0000000140238380
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000

inline int UNITS_GetUnitType(D2UnitStrc* pUnit) { if (!pUnit) return 6; return pUnit->dwUnitType; }

inline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)
{
    switch (UNITS_GetUnitType(pUnit))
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

inline D2CoordStrc CoordsOf(D2UnitStrc* pUnit)
{
    D2CoordStrc t;
    UNITS_GetCoords(pUnit, &t);
    return t;
}

inline void GetXY(D2UnitStrc* pUnit, int* pX, int* pY)
{
    D2CoordStrc t;
    UNITS_GetCoords(pUnit, &t);
    *pX = t.nX;
    *pY = t.nY;
}

inline D2CoordStrc CoordsR(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tCoord;
    default:
        break;
    }
    D2CoordStrc t = { 0, 0 };
    if (pUnit->pDynamicPath)
    {
        t.nX = pUnit->pDynamicPath->wPosX;
        t.nY = pUnit->pDynamicPath->wPosY;
    }
    return t;
}

inline int UNITS_GetMode(D2UnitStrc* pUnit) { if (!pUnit) return 0; return pUnit->mode; }
inline int UNITS_GetId(D2UnitStrc* p) { return p ? p->dwUnitId : -1; }
inline int GetFrame(D2GameStrc* pGame) { if (!pGame) return 0; return pGame->dwGameFrame; }
inline int GetFrame2(D2GameStrc* pGame) { return pGame->dwGameFrame; }
inline int UNITS_GetClassId(D2UnitStrc* pUnit) { if (!pUnit) return -1; return pUnit->dwClassId; }
inline int ClassOf(int n)
{
    switch (n)
    {
    case 0x248:
        return 0x2E9;
    case 0x249:
        return 0x2EA;
    case 0x24A:
        return 0x2EB;
    }
    return 0;
}

inline bool GetClass(int n, int* p)
{
    switch (n)
    {
    case 0x248: *p = 0x2E9; return true;
    case 0x249: *p = 0x2EA; return true;
    case 0x24A: *p = 0x2EB; return true;
    }
    return false;
}

inline D2ActiveRoomStrc* RoomAt(D2UnitStrc* pUnit, const D2CoordStrc& t)
{
    return COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(pUnit), t.nX, t.nY);
}

inline D2UnitStrc* Spawn(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, const int& nClassId, const D2CoordStrc& t)
{
    return sub_00000001403154C0(pGame, pRoom, nClassId, t.nX, t.nY, 1, 0);
}

// Brings out the monster that belongs to one of three objects and opens the object; tries again ten frames later when there is
// no room for it yet.
// 0x0000000140396B10
int sub_0000000140396B10(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused, int nIndex)
{
    if (UNITS_GetMode(pUnit) == 4)
        return 0;
    int nClassId;
    switch (UNITS_GetClassId(pUnit))
    {
    case 0x248:
        nClassId = 0x2E9;
        break;
    case 0x249:
        nClassId = 0x2EA;
        break;
    case 0x24A:
        nClassId = 0x2EB;
        break;
    default:
        return 0;
    }
    D2CoordStrc tCoord;
    D2CoordStrc* pC = &tCoord;
    UNITS_GetCoords(pUnit, pC);
    D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(pUnit), pC->nX, pC->nY);
    if (pRoom)
    {
        D2UnitStrc* pMonster = sub_00000001403154C0(pGame, pRoom, nClassId, pC->nX, pC->nY, 1, 0);
        if (pMonster)
        {
            if (pUnit->mode != 4)
            {
                UNITS_ChangeAnimMode(pUnit, 4);
                pGame->aModes[nIndex] = 4;
            }
            pGame->aUnitIds[nIndex] = pMonster->dwUnitId;
            return 1;
        }
    }
    Event(pGame, pUnit, 7, pGame->dwGameFrame + 10, nullptr, 0, 0, 0);
    return 0;
}
