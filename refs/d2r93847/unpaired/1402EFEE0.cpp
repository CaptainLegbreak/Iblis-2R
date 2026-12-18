// 0x00000001402EFEE0  DUNGEON_GetWarpTileFromRoomAndSourceLevelId (D2MOO D2Dungeon.cpp, 1.14d 0x006195A0)
// D2R passes the data set on, reads the warp record into a local and hands it out at the end, and reads the unit
// type and class id through accessors. mxl2012-d2r: "(dataFlag, room, tile class, &out) linked tile in the
// destination room".
// iblis: std:c++17

struct D2UnitStrc;
struct D2DrlgRoomStrc;
struct D2LvlWarpTxt;

struct D2ActiveRoomStrc
{
    char _unk0x00[0x18];
    D2DrlgRoomStrc* pDrlgRoom;                       // +0x18
    char _unk0x20[0x88];
    D2UnitStrc* pUnitFirst;                          // +0xA8
};

D2ActiveRoomStrc* sub_00000001403DA9A0(unsigned char nDataFlag, D2DrlgRoomStrc* pDrlgRoom, int nSourceLevel, int* pDestinationLevel, D2LvlWarpTxt** ppLvlWarpTxtRecord);   // 0x00000001403DA9A0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
D2UnitStrc* sub_000000014034B4A0_GetRoomNext(D2UnitStrc* pUnit);   // 0x000000014034B4A0

// 0x00000001402EFEE0
D2UnitStrc* DUNGEON_GetWarpTileFromRoomAndSourceLevelId(unsigned char nDataFlag, D2ActiveRoomStrc* pRoom, int nSourceLevel, D2LvlWarpTxt** ppLvlWarpTxtRecord)
{
    int nDestinationLevel;
    D2LvlWarpTxt* pLvlWarpTxtRecord;
    D2ActiveRoomStrc* pDestRoom = sub_00000001403DA9A0(nDataFlag, pRoom->pDrlgRoom, nSourceLevel, &nDestinationLevel, &pLvlWarpTxtRecord);

    D2UnitStrc* pTile = pDestRoom->pUnitFirst;
    for (; pTile; pTile = sub_000000014034B4A0_GetRoomNext(pTile))
    {
        const int nUnitType = UNITS_GetUnitType(pTile);
        const int nClassId = UNITS_GetUnitClassId(pTile, "D2Common\\src\\Dungeon\\Dungeon.cpp", 124);
        if (nUnitType == 5 && nClassId == nDestinationLevel)
        {
            break;
        }
    }

    *ppLvlWarpTxtRecord = pLvlWarpTxtRecord;
    return pTile;
}
