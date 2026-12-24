struct D2ActiveRoomStrc;
struct D2UnitStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140255D60
void sub_0000000140264BB0(D2ActiveRoomStrc* pRoom, int nX, int nY, unsigned int nMask);   // 0x0000000140264BB0

struct Collision_14018B0D0
{
    int nX;                             // 0x00
    int nY;                             // 0x04
    int nWidth;                         // 0x08
    char pad0C[0x14];
    unsigned short* pMask;              // 0x20
};

struct Room_14018B0D0
{
    char pad00[0x38];
    Collision_14018B0D0* pCollision;    // 0x38
};

struct Record_14018B0D0
{
    unsigned short wId;
};

struct Spot_14018B0D0
{
    Record_14018B0D0* pRecord;          // 0x00
    char pad08[0x1C];
    int nX;                             // 0x24
    int nY;                             // 0x28
};

struct Data_14018B0D0
{
    char pad00[0x18];
    Spot_14018B0D0* pSpot;              // 0x18
};

struct Unit_14018B0D0
{
    int dwUnitType;                     // 0x00
    char pad04[0xFC];
    Data_14018B0D0* pData;              // 0x100
};

// For a monster of class 0xA7 with a marked spot: clears the spot and frees the collision there.
// 0x000000014018B0D0
void sub_000000014018B0D0(Unit_14018B0D0* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return;
    Data_14018B0D0* pData = pUnit->pData;
    if (!pData)
        return;
    Spot_14018B0D0* pSpot = pData->pSpot;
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
    sub_0000000140264BB0(pRoom, nX, nYHeld.v, 0x100);
    Room_14018B0D0* pAt = (Room_14018B0D0*)COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nYHeld.v);
    if (!pAt || !pAt->pCollision || !pAt->pCollision->pMask)
        return;
    Collision_14018B0D0* pCollision = pAt->pCollision;
    pCollision->pMask[(long long)((nYHeld.v - pCollision->nY) * pCollision->nWidth) + (nX - pCollision->nX)] &= 0xEFFF;
}
