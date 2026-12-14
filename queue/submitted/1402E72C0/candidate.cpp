void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct D2LogicalSubsetStrc;

struct D2LogicalRoomInfoStrc
{
    unsigned char nFlags;                            // 0x00
    char _unk0x01[0x48 - 0x01];
    D2LogicalSubsetStrc** ppSubsets;                 // 0x48
    int* pRowStarts;                                 // 0x50
    D2LogicalSubsetStrc* pSingleSubset;              // 0x58
};

struct D2RoomStrc_1402E72C0
{
    char _unk0x00[0x60];
    int nTileX;                                      // 0x60
    int nTileY;                                      // 0x64
    char _unk0x68[0xA8 - 0x68];
    D2LogicalRoomInfoStrc* pLogicalRoomInfo;         // 0xA8
};

// sGetLogicalSubsetAtTile: the logical subset covering a tile of the room (the room's single subset when flagged).
// 0x00000001402E72C0
D2LogicalSubsetStrc* sub_00000001402E72C0(D2RoomStrc_1402E72C0* pRoom, int nTileX, int nTileY)
{
    D2LogicalRoomInfoStrc* pInfo = pRoom->pLogicalRoomInfo;
    if (!pInfo)
    {
        sub_0000000140BD1C10("DRLG", 4, "<>", 0, "sGetLogicalSubsetAtTile: ptLogicalRoomInfo is null for ptRoom=%p, nTileX=%d, nTileY=%d, hLogicalRooms=%p", pRoom, nTileX, nTileY, pInfo);
        return 0;
    }
    if (pInfo->nFlags & 1)
        return pInfo->pSingleSubset;
    D2LogicalSubsetStrc** ppRow = pInfo->ppSubsets + pInfo->pRowStarts[nTileY - pRoom->nTileY];
    return ppRow[nTileX - pRoom->nTileX];
}
