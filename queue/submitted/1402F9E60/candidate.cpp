// Iblis-Codex's DRLGROOMTILE_AddTilePresetUnits (Source/D2Common/DRLG/RoomTile.cpp), D2R form.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2DrlgCoordStrc
{
    int nPosX;
    int nPosY;
    int nWidth;
    int nHeight;
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2DrlgLevelStrc
{
    char _unk0x00[0x1F8];
    int nLevelId;                           // +0x1F8
};

struct D2DrlgRoomStrc
{
    char _unk0x00[0x30];
    D2SeedStrc pSeed;                       // +0x30
    char _unk0x38[0x50 - 0x38];
    unsigned int dwFlags;                   // +0x50
    char _unk0x54[0x60 - 0x54];
    D2DrlgCoordStrc pDrlgCoord;             // +0x60
    char _unk0x70[0x90 - 0x70];
    D2DrlgLevelStrc* pLevel;                // +0x90
};

struct D2DrlgTileDataStrc
{
    char _unk0x00[0x18];
    unsigned int dwFlags;                   // +0x18
    char _unk0x1C[0x28 - 0x1C];
    int nTileType;                          // +0x28
};

struct D2UnkDrlgRoomTileStrc
{
    int nLevelId;                           // 0x00
    int nArrayStartId;                      // 0x04
    int nArrayEndId;                        // 0x08
};

struct D2UnkDrlgRoomTileStrc2
{
    int nTileStyle;                         // 0x00
    int nTileSequence;                      // 0x04
    int bIsRightWallWithDoor;               // 0x08
    int nUnitId;                            // 0x0C
    int nUnitType;                          // 0x10
    int nX;                                 // 0x14
    int nY;                                 // 0x18
};

struct D2DataTablesStrc
{
    char _unk0x00[0xF98];
    int nMonStatsTxtRecordCount;            // +0xF98
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

struct D2PresetUnitStrc;

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
extern const D2UnkDrlgRoomTileStrc gaDrlgRoomTileLevelRanges[37];   // 0x0000000141642C00
extern const D2UnkDrlgRoomTileStrc2 gaDrlgRoomTilePresetUnits[];   // 0x0000000141642E30
// Argument 0 of 0x1402CA5D0 is never read, so the link dropped it, and what the original passed is not known: the nullptr stands for it.
D2PresetUnitStrc* sub_00000001402CA5D0(void* pUnused, D2DrlgRoomStrc* pDrlgRoom, int nUnitType, int nUnitId, int nMode, int nX, int nY);   // 0x00000001402CA5D0
// iblis: differs DRLGROOM_AllocPresetUnit: its verified source names the preset unit Node and the room Owner

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

inline int SKILLDESC_ValidateMonsterId(uint8_t nVersion, short nMonsterId)
{
    if (nMonsterId >= 0)
    {
        D2_ASSERT(nVersion >= 1 && nVersion <= 3);
        if (nMonsterId < g_aDataTables[nVersion].pDataTables->nMonStatsTxtRecordCount)
        {
            return nMonsterId;
        }
    }
    return -1;
}

inline int DRLGROOMTILE_FindTilePresetUnitIndex(int nLevelId, unsigned long long nPackedTileInformation, int bIsRightWallWithDoor)
{
    for (int i = 0; i < 37; ++i)
    {
        if (gaDrlgRoomTileLevelRanges[i].nLevelId == nLevelId)
        {
            const int nTileStyle = (nPackedTileInformation >> 20) & 0x3F;
            const int nTileSequence = (unsigned char)(nPackedTileInformation >> 8);

            for (int j = gaDrlgRoomTileLevelRanges[i].nArrayStartId; j <= gaDrlgRoomTileLevelRanges[i].nArrayEndId; ++j)
            {
                if (nTileStyle == gaDrlgRoomTilePresetUnits[j].nTileStyle
                    && nTileSequence == gaDrlgRoomTilePresetUnits[j].nTileSequence
                    && bIsRightWallWithDoor == (gaDrlgRoomTilePresetUnits[j].bIsRightWallWithDoor != 0))
                {
                    return j;
                }
            }
        }
    }

    return -1;
}

// 0x00000001402F9E60
void DRLGROOMTILE_AddTilePresetUnits(uint8_t nVersion, D2DrlgRoomStrc* pDrlgRoom, D2DrlgTileDataStrc* pTileData, unsigned long long nPackedTileInformation, int nX, int nY, int nTileType)
{
    int bIsRightWallWithDoor;
    if (pTileData)
    {
        if (pTileData->dwFlags & 0x20)
        {
            return;
        }

        bIsRightWallWithDoor = pTileData->nTileType == 9;
    }
    else
    {
        bIsRightWallWithDoor = nTileType == 9;
    }

    const int nIndex = DRLGROOMTILE_FindTilePresetUnitIndex(pDrlgRoom->pLevel->nLevelId, nPackedTileInformation, bIsRightWallWithDoor);
    if (nIndex != -1)
    {
        int nPosX = (nX - pDrlgRoom->pDrlgCoord.nPosX) * 5 + gaDrlgRoomTilePresetUnits[nIndex].nX;
        int nPosY = (nY - pDrlgRoom->pDrlgCoord.nPosY) * 5 + gaDrlgRoomTilePresetUnits[nIndex].nY;

        if (nPosX >= 0 && nPosY >= 0 && nPosX < 5 * pDrlgRoom->pDrlgCoord.nWidth && nPosY < 5 * pDrlgRoom->pDrlgCoord.nHeight)
        {
            int nUnitId = gaDrlgRoomTilePresetUnits[nIndex].nUnitId;
            const int nUnitType = gaDrlgRoomTilePresetUnits[nIndex].nUnitType;
            int nMode = 0;
            bool bAdd = true;
            switch (nUnitType)
            {
            case 1:
                nUnitId = SKILLDESC_ValidateMonsterId(nVersion, (short)nUnitId);
                nMode = 1;
                break;

            case 2:
                switch (nUnitId)
                {
                case 91:
                case 92:
                    bAdd = SEED_RollRandomNumber(&pDrlgRoom->pSeed) % 3 != 0;
                    break;
                }
                break;
            }

            if (bAdd && !(bool)((pDrlgRoom->dwFlags >> 21) & 1))
            {
                sub_00000001402CA5D0(nullptr, pDrlgRoom, nUnitType, nUnitId, nMode, nPosX, nPosY);
            }

            if (pTileData)
            {
                pTileData->dwFlags |= 0x20;
            }
        }
    }
}
