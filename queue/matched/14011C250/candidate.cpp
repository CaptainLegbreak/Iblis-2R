// Iblis-Codex: UNITSND_GetUnitFloorMaterial (0x004CADB0, Source/D2Client/UNIT/UnitSnd.cpp).
// The helpers defined inline have no call here: the link inlined them.
struct D2TileLibraryEntryStrc
{
    char pad00[6];
    unsigned short nFlags;                  // 0x06
};
struct D2DrlgTileDataStrc
{
    char pad00[0x20];
    D2TileLibraryEntryStrc* pTile;          // 0x20
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char pad08[0x40 - 8];
    int nNumRooms;                          // 0x40
};
struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x00
    unsigned short nPosX;                   // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short nPosY;                   // 0x06
};
struct D2StaticPathStrc
{
    char pad00[0x10];
    int nPosX;                              // 0x10
    int nPosY;                              // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char pad004[0x38 - 4];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
};
struct D2SoundEnvironStrc
{
    char pad00[0x14];
    int nMaterial;                          // 0x14
    int n18;                                // 0x18
};
struct Entry_1400EEAE0
{
    char pad00[0x3C];
    D2SoundEnvironStrc tClassic;            // 0x3C
    D2SoundEnvironStrc tRemastered;         // 0x58
    char pad74[0xC0 - 0x74];
};
struct DataTables_14009AA00
{
    char unk0x00[0x500];
    Entry_1400EEAE0* pEntries;             // 0x538
    int nEntries;                      // 0x540
};

extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0
extern bool g_0000000141C79046;   // 0x0000000141C79046
extern bool g_0000000141D2591C;   // 0x0000000141D2591C
extern Entry_1400EEAE0 g_0000000141DEBE90;   // 0x0000000141DEBE90
int sub_000000014009AD10();   // 0x000000014009AD10
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
D2DrlgTileDataStrc* sub_000000014011C1B0(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014011C1B0

inline Entry_1400EEAE0* SOUNDHDR_GetSoundEnvironTxtRecord(int nEnviron)
{
    if ((*(char*)&g_0000000141D2591C))
        return &g_0000000141DEBE90;
    if (nEnviron < 0 || nEnviron >= g_0000000141D259F0->nEntries)
        return nullptr;
    return &g_0000000141D259F0->pEntries[nEnviron];
}
inline D2SoundEnvironStrc* SOUNDHDR_GetSoundEnviron(int nEnviron)
{
    Entry_1400EEAE0* pRecord = SOUNDHDR_GetSoundEnvironTxtRecord(nEnviron);
    if (pRecord)
    {
        if ((*(char*)&g_0000000141C79046))
            return &pRecord->tRemastered;
        return &pRecord->tClassic;
    }
    return nullptr;
}
inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nPosX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nPosX;
        return 0;
    }
}
inline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nPosY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nPosY;
        return 0;
    }
}
__forceinline int UNITSND_GetTileMaterial(D2DrlgTileDataStrc* pTileData)
{
    D2TileLibraryEntryStrc* pTile = pTileData->pTile;
    if (pTile)
    {
        const unsigned short nFlags = pTile->nFlags;
        if (nFlags & 0x20)
            return 1;
        if (nFlags & 8)
            return 2;
        if (nFlags & 0x10)
            return 3;
        if (nFlags & 0x40)
            return 4;
        if (nFlags & 0x80)
            return 6;
        if (nFlags & 0x400)
            return 5;
    }
    return 0;
}

// The material of the floor tile under a unit, or the sound environment's own when the tile names none.
// 0x000000014011C250
int UNITSND_GetUnitFloorMaterial(D2UnitStrc* pUnit)
{
    D2SoundEnvironStrc* pSoundEnviron = SOUNDHDR_GetSoundEnviron(sub_000000014009AD10());
    int nDefault = 1;
    if (pSoundEnviron && pSoundEnviron->nMaterial > 0 && pSoundEnviron->nMaterial < 7)
        nDefault = pSoundEnviron->nMaterial;

    int nMaterial = 0;
    const int nX = CLIENTS_GetUnitX(pUnit);
    const int nY = CLIENTS_GetUnitY(pUnit);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return 0;

    D2DrlgTileDataStrc* pTileData = sub_000000014011C1B0(pRoom, nX, nY);
    if (pTileData)
    {
        nMaterial = UNITSND_GetTileMaterial(pTileData);
    }
    else
    {
        const int nRooms = pRoom->nNumRooms;
        D2ActiveRoomStrc** ppRooms = pRoom->ppRoomList;
        for (int i = 0; i < nRooms; ++i, ++ppRooms)
        {
            pTileData = sub_000000014011C1B0(*ppRooms, nX, nY);
            if (pTileData)
            {
                nMaterial = UNITSND_GetTileMaterial(pTileData);
                break;
            }
        }
    }

    return nMaterial ? nMaterial : nDefault;
}
