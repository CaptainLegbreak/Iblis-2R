typedef unsigned short uint16_t;
struct D2GameStrc;
struct D2ActiveRoomStrc;
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int dwPosX;                             // 0x10
    int dwPosY;                             // 0x14
};
struct D2DynamicPathStrc
{
    uint16_t wOffsetX;                      // 0x00
    uint16_t wPosX;                         // 0x02
    uint16_t wOffsetY;                      // 0x04
    uint16_t wPosY;                         // 0x06
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x38 - 0x04];
    union
    {
        D2StaticPathStrc* pStaticPath;      // 0x38
        D2DynamicPathStrc* pDynamicPath;    // 0x38
    };
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0

inline int GetUnitX_1403E4640(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->dwPosX;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->wPosX;
    return 0;
}

inline int GetUnitY_1403E4640(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->dwPosY;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->wPosY;
    return 0;
}

struct SpawnArgs_1403E4640
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int n2C;                                // 0x2C
    short n30;                              // 0x30
    void* p38;                              // 0x38

    SpawnArgs_1403E4640() {}
};
void* Spawn(SpawnArgs_1403E4640* pArgs);   // 0x00000001403E3D80

// Fills the spawn arguments with the unit's room and position and the given values, then spawns through 0x1403E3D80.
// 0x00000001403E4640
void* sub_00000001403E4640(D2GameStrc* pGame, D2UnitStrc* pUnit, int n18, int n1C, int n2C, short n30)
{
    SpawnArgs_1403E4640 tArgs;
    tArgs.n18 = n18;
    tArgs.n1C = n1C;
    tArgs.p38 = nullptr;
    tArgs.n20 = 0;
    tArgs.pRoom = UNITS_GetRoom(pUnit);
    tArgs.n2C = n2C;
    tArgs.n30 = n30;
    tArgs.pGame = pGame;
    tArgs.p10 = nullptr;
    tArgs.nX = GetUnitX_1403E4640(pUnit);
    tArgs.nY = GetUnitY_1403E4640(pUnit);
    return Spawn(&tArgs);
}
