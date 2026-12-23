struct D2ActiveRoomStrc;
struct D2UnitStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
void sub_00000001402AC920(D2ActiveRoomStrc* pRoom, int nX, int nY, unsigned int nMask);   // 0x00000001402AC920

struct Collision_1401CD5B0
{
    int nX;                             // 0x00
    int nY;                             // 0x04
    int nWidth;                         // 0x08
    char pad0C[0x14];
    unsigned short* pMask;              // 0x20
};

struct Room_1401CD5B0
{
    char pad00[0x38];
    Collision_1401CD5B0* pCollision;    // 0x38
};

struct Record_1401CD5B0
{
    unsigned short wId;
};

struct Spot_1401CD5B0
{
    Record_1401CD5B0* pRecord;          // 0x00
    char pad08[0x1C];
    int nX;                             // 0x24
    int nY;                             // 0x28
};

struct Data_1401CD5B0
{
    char pad00[0x18];
    Spot_1401CD5B0* pSpot;              // 0x18
};

struct Unit_1401CD5B0
{
    int dwUnitType;                     // 0x00
    char pad04[0xFC];
    Data_1401CD5B0* pData;              // 0x100
};

// For a monster of class 0xA7 with a marked spot: clears the spot and frees the collision there.
// 0x00000001401CD5B0
void sub_00000001401CD5B0(Unit_1401CD5B0* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return;
    Data_1401CD5B0* pData = pUnit->pData;
    if (!pData)
        return;
    Spot_1401CD5B0* pSpot = pData->pSpot;
    if (!pSpot || pSpot->pRecord->wId != 0xA7)
        return;
    int nX = pSpot->nX;
    struct { int v; } nYHeld;   // non-original: a one-member struct decides the register
    nYHeld.v = pSpot->nY;
    if (!nX && !nYHeld.v)
        return;
    pSpot->nX = 0;
    pSpot->nY = 0;
    if (!COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom((D2UnitStrc*)pUnit), nX, nYHeld.v))
        return;
    D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom((D2UnitStrc*)pUnit), nX, nYHeld.v);
    if (!pRoom)
        return;
    sub_00000001402AC920(pRoom, nX, nYHeld.v, 0x100);
    Room_1401CD5B0* pAt = (Room_1401CD5B0*)COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nYHeld.v);
    if (!pAt || !pAt->pCollision || !pAt->pCollision->pMask)
        return;
    Collision_1401CD5B0* pCollision = pAt->pCollision;
    pCollision->pMask[(long long)((nYHeld.v - pCollision->nY) * pCollision->nWidth) + (nX - pCollision->nX)] &= 0xEFFF;
}
